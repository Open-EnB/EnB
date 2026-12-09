/* combosearch.py's inner loop: every name of 1..DEPTH vocabulary words + a suffix, as one class's name, against that
** class's thunk slots (LINK's hash runs left to right, so each word extends saved states).
**	combosearch PRIME DEPTH KMIN THRESHOLD WORDFILE [THREADS] < job
** job: "slots suffixes"; the suffixes, one per line; per slot "near_lo near_hi ln(forms x prob) forms", then per form
** two lines: the decorated name before the class's first spelling, and after it (\x01 = the class again).
** Output: ln(chance without tries), hits/slots, name; only names with KMIN hits and ln(chance) < THRESHOLD.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <pthread.h>
typedef unsigned u;
static inline u st(u h,const char*s){for(;*s;s++){u c=(u)(int)*s;h=h+(c<<18)+c+((h>>1)^h);}return h;}
static u PR; static int NS,NF,W,SX,KM,DEPTH; static int lo[32],hi[32]; static double lp[32];
static int fs[64]; static u h0[64]; static char post[64][1500]; static char (*wd)[40]; static char sx[32][40];
static int nextw; static pthread_mutex_t mu=PTHREAD_MUTEX_INITIALIZER; static double thr;
static inline int bkt(u h){h%=PR;u b=h%8192;return b<6856?h%16384:b;}
static u fin(u h,const char*p,const char*cls){for(;*p;p++){ if(*p==1){h=st(h,cls);continue;} u c=(u)(int)*p;h=h+(c<<18)+c+((h>>1)^h);}return h;}
static void leaf(const u*h,const char*cls0){
 char cls[200]; for(int s=0;s<SX;s++){ int built=0,miss=0,k=0;double l=0;int f=0; int L=0;
  strcpy(cls,cls0);strcat(cls,sx[s]);
  for(int i=0;i<NS;i++){int ok=0;for(;f<NF&&fs[f]==i;f++){ if(ok)continue; u x=st(h[f],sx[s]); int b=bkt(fin(x,post[f],cls)); if(b>=lo[i]&&b<=hi[i])ok=1;}
   if(ok){k++;l+=lp[i];} else if(++miss>NS-KM)break;}
  if(k>=KM&&miss<=NS-KM){double c=l+lgamma(NS+1)-lgamma(k+1)-lgamma(NS-k+1); if(c<thr){pthread_mutex_lock(&mu);printf("%.2f\t%d/%d\t%s\n",c,k,NS,cls);fflush(stdout);pthread_mutex_unlock(&mu);}}
 }}
static void dfs(const u*h,char*cls,int d){ for(int w=0;w<W;w++){u g[64];for(int f=0;f<NF;f++)g[f]=st(h[f],wd[w]);int n=strlen(cls);strcpy(cls+n,wd[w]);leaf(g,cls);if(d>1)dfs(g,cls,d-1);cls[n]=0;}}
static void*run(void*a){for(;;){pthread_mutex_lock(&mu);int w=nextw++;pthread_mutex_unlock(&mu);if(w>=W)return 0;u g[64];for(int f=0;f<NF;f++)g[f]=st(h0[f],wd[w]);char c[200];strcpy(c,wd[w]);leaf(g,c);if(DEPTH>1)dfs(g,c,DEPTH-1);}}
int main(int c,char**v){ PR=atoi(v[1]);DEPTH=atoi(v[2]);KM=atoi(v[3]);thr=atof(v[4]);FILE*f=fopen(v[5],"r");char b[1600];wd=malloc(40*200000);
 while(fgets(b,1600,f)){b[strcspn(b,"\n")]=0;if(strlen(b)<40)strcpy(wd[W++],b);} 
 int n;fgets(b,1600,stdin);sscanf(b,"%d %d",&NS,&SX);for(int i=0;i<SX;i++){fgets(b,1600,stdin);b[strcspn(b,"\n")]=0;strcpy(sx[i],b);}
 for(int i=0;i<NS;i++){int nf;fgets(b,1600,stdin);sscanf(b,"%d %d %lf %d",&lo[i],&hi[i],&lp[i],&nf);for(int j=0;j<nf;j++){fgets(b,1600,stdin);b[strcspn(b,"\n")]=0;h0[NF]=st(0,b);fgets(b,1600,stdin);b[strcspn(b,"\n")]=0;strcpy(post[NF],b);fs[NF]=i;NF++;}}
 int nt=c>6?atoi(v[6]):8;pthread_t t[64];for(int i=0;i<nt;i++)pthread_create(t+i,0,run,0);for(int i=0;i<nt;i++)pthread_join(t[i],0);return 0;}

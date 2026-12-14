/* combosearch.c with prefix groups (2026-12-13): slots whose templates share the text before the unknown alias
** (LINK's hash forgets the front: workflow.md 3.6 (g), (j)), so a group counts once: hit when any of its slots is.
**	statesearch_combo PRIME DEPTH KMIN THRESHOLD WORDFILE THREADS < job
** job: "NS SX G"; SX suffix lines; G lines "ln(group chance)"; NS slot lines "lo hi nf gid" (sorted by gid), each
** followed by nf form pairs (prefix line, post line; \x01 in post = the name again).
** Output: ln(chance without tries), groups hit/groups, name.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <pthread.h>
typedef unsigned u;
static inline u st(u h,const char*s){for(;*s;s++){u c=(u)(int)*s;h=h+(c<<18)+c+((h>>1)^h);}return h;}
#define MS 256
#define MF 1024
static u PR; static int NS,NF,W,SX,KM,DEPTH,G; static int lo[MS],hi[MS],gid[MS],nfs[MS]; static double lg[MS];
static int fs[MF]; static u h0[MF]; static char post[MF][1200]; static char (*wd)[96]; static char sx[32][40];
static int nextw; static pthread_mutex_t mu=PTHREAD_MUTEX_INITIALIZER; static double thr;
static inline int bkt(u h){h%=PR;u b=h%8192;return b<6856?h%16384:b;}
static u fin(u h,const char*p,const char*cls){for(;*p;p++){ if(*p==1){h=st(h,cls);continue;} u c=(u)(int)*p;h=h+(c<<18)+c+((h>>1)^h);}return h;}
static void leaf(const u*h,const char*cls0){
 char cls[400];
 for(int s=0;s<SX;s++){
  int k=0,miss=0;double l=0;int f=0,gh=0,cur=-1;
  strcpy(cls,cls0);strcat(cls,sx[s]);
  for(int i=0;i<NS;i++){
   if(gid[i]!=cur){ if(cur>=0){ if(gh){k++;l+=lg[cur];} else if(++miss>G-KM)break; } cur=gid[i];gh=0; }
   if(gh){f+=nfs[i];continue;}
   for(int j=0;j<nfs[i];j++,f++){ if(gh)continue; u x=st(h[f],sx[s]); int b=bkt(fin(x,post[f],cls)); if(b>=lo[i]&&b<=hi[i])gh=1;}
  }
  if(miss<=G-KM && cur>=0){ if(gh){k++;l+=lg[cur];} else miss++; }
  if(k>=KM&&miss<=G-KM){double c=l+lgamma(G+1)-lgamma(k+1)-lgamma(G-k+1); if(c<thr){pthread_mutex_lock(&mu);printf("%.2f\t%d/%d\t%s\n",c,k,G,cls);fflush(stdout);pthread_mutex_unlock(&mu);}}
 }}
static void dfs(const u*h,char*cls,int d){ for(int w=0;w<W;w++){u g[MF];for(int f=0;f<NF;f++)g[f]=st(h[f],wd[w]);int n=strlen(cls);strcpy(cls+n,wd[w]);leaf(g,cls);if(d>1)dfs(g,cls,d-1);cls[n]=0;}}
static void*run(void*a){for(;;){pthread_mutex_lock(&mu);int w=nextw++;pthread_mutex_unlock(&mu);if(w>=W)return 0;u g[MF];for(int f=0;f<NF;f++)g[f]=st(h0[f],wd[w]);char c[400];strcpy(c,wd[w]);leaf(g,c);if(DEPTH>1)dfs(g,c,DEPTH-1);}}
int main(int c,char**v){ PR=atoi(v[1]);DEPTH=atoi(v[2]);KM=atoi(v[3]);thr=atof(v[4]);FILE*f=fopen(v[5],"r");char b[1600];wd=malloc(96*(size_t)2000000);
 while(fgets(b,1600,f)){b[strcspn(b,"\n")]=0;if(strlen(b)<96&&W<2000000)strcpy(wd[W++],b);}
 fgets(b,1600,stdin);sscanf(b,"%d %d %d",&NS,&SX,&G);
 for(int i=0;i<SX;i++){fgets(b,1600,stdin);b[strcspn(b,"\n")]=0;strcpy(sx[i],b);}
 for(int i=0;i<G;i++){fgets(b,1600,stdin);sscanf(b,"%lf",&lg[i]);}
 for(int i=0;i<NS;i++){fgets(b,1600,stdin);sscanf(b,"%d %d %d %d",&lo[i],&hi[i],&nfs[i],&gid[i]);
  for(int j=0;j<nfs[i];j++){fgets(b,1600,stdin);b[strcspn(b,"\n")]=0;h0[NF]=st(0,b);fgets(b,1600,stdin);b[strcspn(b,"\n")]=0;strcpy(post[NF],b);fs[NF]=i;NF++;}}
 int nt=c>6?atoi(v[6]):8;pthread_t t[64];for(int i=0;i<nt;i++)pthread_create(t+i,0,run,0);for(int i=0;i<nt;i++)pthread_join(t[i],0);return 0;}

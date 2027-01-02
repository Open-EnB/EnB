"""The order C1XX walks a unit's vtables in, traced (2027-01-01). Needs the host's VC6 and the `frida` package; changes no file of the
tree: it works on a copy of app/ in .work/len.

    python docs/attempts/vtable_walk/vtablewalk.py app/client/co.cpp 0 3 8

Each number K renames every UnknownNN of the copy to a name K letters longer. Per K: whether the classes come in the order of their
address & 0x3FFF, and the same question for wrong masks (the null). Read in C1XX.DLL (12.00.8804): 0x1040776F inserts a class into the
sorted list at 0x104D76C4 (compared by 0x104076D4: address & 0x3FFF, ties by search), 0x10443350 walks it at the end of the unit,
0x104B08BE makes each adjustor thunk.
"""
import sys,threading,os,re,subprocess,shutil,time
R=__import__('os').path.abspath(__file__).replace(chr(92),'/').rsplit('/docs/',1)[0]; os.chdir(R); sys.path[:0]=['tools/vc6','tools/re']
import frida, emitorder as e, lagmodel as l
W=os.path.join(R,'.work','len'); SRC=W+'/src'; V=W+'/v'
if not os.path.isdir(SRC):
    os.makedirs(SRC); subprocess.run('git archive HEAD app stubs | tar -x -C .work/len/src',shell=True,check=True,executable=None)
NOT=re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\b([Uu])nknown([0-9A-Fa-f]{1,4})\b',re.S)
def tree(k,only=None):
    shutil.rmtree(V,ignore_errors=True); shutil.copytree(SRC,V)
    if k is None: return
    def r(m):
        if not m[1] or m[2]=='E20' or (only and m[2] not in only): return m.group()
        return ('Renamed' if m[1]=='U' else 'renamed')+'x'*k+m[2]
    for d,_,fs in os.walk(V):
        for f in fs:
            if f.endswith(('.cpp','.h','.inl')):
                p=os.path.join(d,f); s=open(p,encoding='latin-1',newline='').read(); t=NOT.sub(r,s)
                if t!=s: open(p,'w',encoding='latin-1',newline='').write(t)
uf=l.unit_flags
def flags(path,inc=()):
    s=uf(os.path.join(R,os.path.relpath(path,V)),inc)
    for a in (R,R.replace('/','\\')):
        for sub in ('app','stubs'):
            s=re.sub(re.escape(a)+r'([\\/])'+sub,lambda m:V.replace('/','\\')+'\\'+sub,s,flags=re.I)
    return s
l.unit_flags=flags
def run(unit):
    p=os.path.join(V,unit); return e.compile_unit(p,open(p,encoding='latin-1').read())
def keys(path):
    t=os.path.basename(path)[:-4]+'__emit'; d=os.path.join(l.WORK,'units'); src=os.path.join(d,t+'.cpp')
    exe=os.path.join(l.vc6_root(),'VC98','BIN','cl.exe')
    cmd='"%s" %s /Fo"%s" /Fp"%s" "%s"'%(exe,flags(path),os.path.join(d,t+'.obj'),os.path.join(d,t+'.pch'),src)
    f=os.path.join(d,t+'.pch'); os.path.exists(f) and os.remove(f)
    pid=frida.spawn(cmd if 0 else [exe]+[a.replace('"','') for a in re.findall(r'(?:[^\s"]|"[^"]*")+',cmd)[1:]],env=l.cl_env(),cwd=d,stdio='pipe')
    s=frida.attach(pid); ev=threading.Event(); got=[]
    sc=s.create_script(JS); sc.on('message',lambda m,_:(got.append(m.get('payload',m)),ev.set())); sc.load(); frida.resume(pid)
    ev.wait(40); return got[0] if got else None
JS='''
let on=false; const ins=[],walk=[],th=[];
function arm(m){ if(on)return; on=true; const d=m.base.sub(ptr("0x10400000"));
 const nm=c=>{try{const n=c.add(8).readPointer(); return [n.readU32(),n.add(4).readU32(),n.add(8).readU32()].map(x=>x.toString(16)).join("/");}catch(e){return "?";}};
 Interceptor.attach(ptr("0x1040776f").add(d),{onEnter(a){ if(this.returnAddress.equals(ptr("0x104305ae").add(d))) ins.push(a[1].toUInt32()); }});
 Interceptor.attach(ptr("0x10443426").add(d),{onEnter(a){ walk.push(a[1].toUInt32()); }});
 Interceptor.attach(ptr("0x104b08be").add(d),{onEnter(a){ th.push([walk.length-1,this.context.esp.add(4).readPointer().add(8).readU32()]); }}); }
Process.attachModuleObserver({onAdded(m){const n=m.name.toUpperCase(); if(n=="C1XX.DLL")arm(m); if(n=="C2.DLL")send({ins,walk,th});}});
'''
u=sys.argv[1]
for n in sys.argv[2:]:
    tree(int(n)); run(u); r=keys(os.path.join(V,u)); w=list(dict.fromkeys(r['walk'])); i=r['ins']
    pos={c:j for j,c in enumerate(i)}
    M=lambda m:w==sorted(w,key=lambda c:(c&m))
    print(os.path.basename(u),"k",n,"classes",len(w),"| in order of address & 0x3FFF:",M(0x3fff),"| null: 0xFFF",M(0xfff),"0x1FFF",M(0x1fff),"0x7FFF",M(0x7fff),"0xFFFF",M(0xffff),"full",M(0xffffffff),"| thunk classes",len(set(r["walk"][a] for a,d in r["th"])),flush=True)

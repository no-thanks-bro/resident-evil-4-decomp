"""Hundreds of forms of one function in one compile: all versions of a file (`//== NAME` lines, as for tools/try.py --variants)
become functions F0_, F1_, ... of one source, and their assembly text is compared with a target. Made for getKeySS.

    tools/dk.sh python3 process/notes/mass_forms.py ONE.cpp --make     the parked form alone: writes scratch/target.s (with t2 for t1)
    tools/dk.sh python3 process/notes/mass_forms.py V.cpp [--all | --show NAME | --grep REGEX]

For a function of another file: PC=1, TG=<file of the target text>, B=<functions in one compile>; scratch/pc_head.h is that file as `tools/cc.py SRC -E`
gives it, cut off in front of its first function, scratch/pc_mac.h its macros (`cpp -dM`). The name of the function stands in main(). For
the target take the nearest form (--make) and put the game's registers into it.
"""
import sys,re,subprocess,os,tempfile,collections,concurrent.futures as cf
sys.path.insert(0,'tools'); import late_loads
CC=os.path.abspath(late_loads.COPY)
HEAD='''typedef unsigned int u32; typedef unsigned short u16; typedef unsigned char u8; typedef signed char s8; typedef short s16; typedef int s32; typedef float f32; typedef long s64; typedef unsigned long u64;
union KEY_FLOAT { u32 bits; u8 part[4]; };
#define READ_SHORT(to, p) ((to) = (s16)((p)[0] | (p)[1] << 8) * 0.0001f)
int key_is_aligned = 0;
'''
import os as _o
if _o.environ.get('PC'): HEAD=open('scratch/pc_mac.h').read()+open('scratch/pc_head.h').read()
TG=_o.environ.get('TG','scratch/target.s')
def norm(t):
    out=[];lab={}
    for l in t.split('\n'):
        l=l.strip()
        if not l or re.match(r'(#|\.(loc|file|stab|frame|mask|fmask|set|align|ent|end|globl|type|size|def|scl|text|section|LFB|LFE)|\$?\.?L(M|BB|BE|FB|FE|text|m)\w*)',l): continue
        l=re.sub(r'\s*#.*','',l)
        if re.match(r'\$?\.?L\w+:$',l): l='LAB'
        l=re.sub(r'\$L\d+','LAB',l); l=re.sub(r'\s+',' ',l)
        out.append(l)
    return out
def comp(text,dump=False):
    with tempfile.TemporaryDirectory() as d:
        open(d+'/a.cpp','w').write(text)
        subprocess.run(['cpp','-x','c','-undef','-P',d+'/a.cpp',d+'/x.i'],check=True)
        r=subprocess.run(['wibo',CC,'-quiet','-O2','-G0','-g','-fno-exceptions','-w']+(['-dg','-dumpbase','x.i'] if 1 else [])+['x.i','-o','x.s'],cwd=d,capture_output=True,text=True)
        if r.returncode: return None,None,r.stderr
        return open(d+'/x.s',errors='replace').read(),open(d+'/x.i.greg',errors='replace').read(),r.stderr
def funcs(s,names):
    res={}
    for n in names:
        m=re.search(r'^(%s__\w+):\n(.*?)^\s*\.end\s+\1'%n,s,re.S|re.M)
        if m: res[n]=norm(m[2])
    return res
def load(f):
    t=open(f).read(); p=re.split(r'^//== (\S+)\n',t,flags=re.M)
    return p[0],list(zip(p[1::2],p[2::2]))
def main():
    head,vs=load(sys.argv[1])
    tgt=[l.strip() for l in open(TG) if l.strip()] if os.path.exists(TG) else None
    B=int(os.environ.get('B','60')); chunks=[vs[i:i+B] for i in range(0,len(vs),B)]
    def run(ch):
        res=[]
        body=HEAD+head+'\n'.join(re.sub(r'(static )?(\S+) (?:getKeySS|PenClothMove3)\(',r'\2 F%d_('%i,v[1]) for i,v in enumerate(ch))
        s,g,e=comp(body)
        if s is None:
            if len(ch)==1: return [(ch[0][0],None,None,e.strip().split('\n')[-1])]
            h=len(ch)//2; return run(ch[:h])+run(ch[h:])
        fs=funcs(s,['F%d_'%i for i in range(len(ch))])
        for i,v in enumerate(ch):
            j=g.find(' F%d_('%i); k=g.find(';; Function',j+5); gg=g[j:k if k>0 else None]
            now=re.findall(r'Register (\d+) now in (\d+)',gg)
            res.append((v[0],fs.get('F%d_'%i),now,''))
        return res
    out=[]
    with cf.ThreadPoolExecutor(8) as ex:
        for r in ex.map(run,chunks): out+=r
    if '--make' in sys.argv:
        t='\n'.join(out[0][1]); open(TG,'w').write(t if os.environ.get('PC') else re.sub(r'\$9\b','$10',t)); print(len(out[0][1])); return
    import difflib
    if '--show' in sys.argv:
        for n,a,now,e in out:
            if n==sys.argv[sys.argv.index('--show')+1]: print(now); print('\n'.join(difflib.unified_diff(tgt,a,'game','ours',n=1,lineterm='')))
        return
    rows=[];errs=collections.Counter()
    for n,a,now,e in out:
        if a is None: errs[e]+=1; continue
        sm=difflib.SequenceMatcher(None,a,tgt,autojunk=False); eq=sum(b.size for b in sm.get_matching_blocks())
        t2=any(re.search(r'\$10\b',l) for l in a) and not any(re.search(r'\$9\b',l) for l in a)
        sig=[l.split('(')[1][:-1] for l in a if 'vf28' in l and '(' in l][-2:] if _o.environ.get('PC') else now
        rows.append((100*eq/max(len(a),len(tgt)),t2,n,sig))
    rows.sort(key=lambda r:-r[0])
    if '--grep' in sys.argv:
        rx=sys.argv[sys.argv.index('--grep')+1]; rows=[r for r in rows if re.search(rx,r[2])]
    print(len(rows),'ok; errors',errs.most_common(5)); print('MATCHES',[r[2] for r in rows if r[0]==100])
    if '--all' in sys.argv:
        for r in rows: print(' %.1f'%r[0],*r[1:])
        return
    print('best'); [print(' %.1f'%r[0],*r[1:]) for r in rows[:12]]
    print("with t2")
    for r in [r for r in rows if r[1]][:15]: print(' %.1f'%r[0],*r[1:])
main()

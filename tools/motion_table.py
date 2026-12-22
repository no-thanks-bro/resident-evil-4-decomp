"""The table of motions that a weapon gives the player, as source lines.

    motion_table.py setMotion__9cObjRugerP7cPlayer

prints `pl->field_0x528[n] = WepData(m);` for every entry, in the order of the function. An entry it
cannot follow comes out as `???`; the calls at the end of the function are not printed.
"""
import re
import subprocess
import sys


def gen(f):
    t=subprocess.run(['python3','tools/funcasm.py',f],capture_output=True,text=True).stdout
    out=[];base=idx=None;reg={}
    for l in t.splitlines():
        m=re.match(r'\s+(lw|addu|sw|jalr|jal)\s+(\S+)(?:, (.*?))?\s*(#.*)?$',l)
        if not m: continue
        op,a,b=m.group(1),m.group(2),m.group(3) or ''
        if op=='lw':
            k=re.match(r'0x([0-9A-F]+)\((\S+)\)',b)
            if not k: reg[a]='pG';continue
            o=int(k.group(1),16);r=reg.get(k.group(2))
            if r=='pG': reg[a]='F%X'%o
            elif isinstance(r,str) and r[0]=='F': reg[a]=(r,o//4)
            elif o==0x528: reg[a]='T'
            else: reg[a]=None
        elif op=='addu':
            c=[reg.get(x.strip()) for x in b.split(',')]
            c=[x for x in c if isinstance(x,tuple)]
            reg[a]=c[0] if c else None
        elif op=='sw':
            k=re.match(r'0x([0-9A-F]+)\((\S+)\)',b)
            v=reg.get(a)
            if k and reg.get(k.group(2))=='T':
                n=int(k.group(1),16)//4
                if isinstance(v,tuple):
                    e='WepData(%d)'%v[1] if v[0]=='F4C' else 'DataAdr(pG->field_0x%s, %d)'%(v[0][1:].lower(),v[1])
                else: e='0' if a=='$zero' else '???'
                out.append('    pl->field_0x528[0x%02X] = %s;'%(n,e))
    return '\n'.join(out)


if __name__ == '__main__':
    if len(sys.argv) != 2 or sys.argv[1].startswith('-'):
        sys.exit(__doc__)
    print(gen(sys.argv[1]))

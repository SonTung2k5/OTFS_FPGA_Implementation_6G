"""Instance-to-instance connections of every module in rtl/, followed through wires and assigns."""
import re, glob, pathlib
R=pathlib.Path(__file__).resolve().parents[4].as_posix()+'/'
def paren(s,i):
    d=0
    for j in range(i,len(s)):
        d+={'(':1,')':-1}.get(s[j],0)
        if d==0: return s[i+1:j],j+1
def split(s):
    out,d,c=[],0,''
    for ch in s:
        d+=(ch in '([{')-(ch in ')]}')
        if ch==',' and d==0: out.append(c);c=''
        else: c+=ch
    return [x.strip() for x in out+[c] if x.strip()]
ids=lambda e:set(re.findall(r"(?<![\w'.])[A-Za-z_]\w*",e))
M={}
for p in sorted(glob.glob(R+'rtl/**/*.v',recursive=True)):
    s=re.sub(r'//.*|/\*[\s\S]*?\*/','',open(p,encoding='utf-8').read())
    for m in re.finditer(r'\bmodule\s+(\w+)\s*',s):
        i=m.end()
        if s[i]=='#': _,i=paren(s,s.index('(',i))
        i=s.index('(',i); blk,i=paren(s,i); ports={};d=None
        for it in split(blk):
            h=re.match(r'(input|output)\b',it); d=h[1] if h else d
            ports[re.findall(r'\w+',it)[-1]]=d
        M[m[1]]=dict(ports=ports,body=s[i:s.index('endmodule',i)],path=p[len(R):])
def insts(name):
    b,out=M[name]['body'],{}
    for c in M:
        for m in re.finditer(rf'(?m)^\s*{c}\b\s*',b):
            i=m.end()
            if b[i]=='#': _,i=paren(b,b.index('(',i))
            n=re.match(r'\s*(\w+)\s*\(',b[i:])
            if not n: continue
            blk,_=paren(b,i+n.end()-1)
            out[n[1]]=(c,{k[1]:k[2] for k in (re.match(r'\.(\w+)\s*\(([\s\S]*)\)$',x) for x in split(blk)) if k})
    return out
def edges(name):
    b,I=M[name]['body'],insts(name); dep={}
    for m in re.finditer(r'\b(?:assign|wire)\b([^;]*);',b):
        for it in split(m[1]):
            e=re.match(r'(?:signed\s*)?(?:\[[^\]]*\]\s*)?(\w+)(?:\[[^\]]*\])?\s*=(?!=)([\s\S]*)',it)
            if e:
                for x in ids(e[2]): dep.setdefault(x,set()).add(e[1])
    E={}
    top=M[name]['ports']
    src=[(n,p,ids(k[p])) for n,(c,k) in I.items() for p in k if M[c]['ports'][p]=='output']
    src+=[('IN',p,{p}) for p,d in top.items() if d=='input' and p not in('clk','rst')]
    for n,p,nets in src:
        seen,st=set(nets),list(nets)
        while st:
            for y in dep.get(st.pop(),()):
                if y not in seen: seen.add(y);st.append(y)
        for n2,(c2,k2) in I.items():
            for p2,ex in k2.items():
                if M[c2]['ports'][p2]=='input' and p2 not in('clk','rst') and ids(ex)&seen: E.setdefault((n,n2),set()).add(f'{p}>{p2}')
        for q,d in top.items():
            if d=='output' and q in seen: E.setdefault((n,'OUT'),set()).add(f'{p}>{q}')
    return E
if __name__=='__main__':
    for m in M:
        if insts(m):
            print('==',m,{n:c for n,(c,_) in insts(m).items()})
            for (a,b),v in sorted(edges(m).items()): print('  ',a,'->',b,':',' '.join(sorted(v))[:150])

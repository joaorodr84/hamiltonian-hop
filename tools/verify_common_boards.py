import json,sys,itertools,gzip
R='data/cangupa/packs.json'
def load(W,H):
    d={}
    for l in gzip.open(f'data/common-boards/{W}x{H}.csv.gz','rt'):
        a,b=l.split(','); d[int(a,16)]=int(b,16)
    return d
def syms(W,H):
    ps=[]
    for t in range(8):
        if t>=4 and W!=H: break
        p=[]
        for y in range(H):
            for x in range(W):
                a,b=x,y
                if t&1:a=W-1-a
                if t&2:b=H-1-b
                nx,ny=(b,a) if t&4 else (a,b)
                p.append(ny*W+nx)
        ps.append(p)
    return ps
def solve(W,H,mask,s):
    N=W*H; cells=[i for i in range(N) if mask>>i&1]
    def nbrs(v):
        x,y=v%W,v//W
        for dx,dy in((1,0),(-1,0),(0,1),(0,-1)):
            for t in(1,2):
                nx,ny=x+dx*t,y+dy*t
                if 0<=nx<W and 0<=ny<H and mask>>(ny*W+nx)&1: yield ny*W+nx
    sys.setrecursionlimit(1000)
    def go(c,vis,n):
        if n==len(cells): return True
        return any(go(v,vis|1<<v,n+1) for v in nbrs(c) if not vis>>v&1)
    return go(s,1<<s,1)
# 1) independent brute-force on 3x3 and 4x3: all (mask,start) incl. non-canonical
for W,H in((3,3),(4,3)):
    d=load(W,H); ps=syms(W,H); N=W*H; bad=0; pl=set()
    for mask in range(1<<N):
        if bin(mask).count('1')<2: continue
        st=0
        for s in range(N):
            if mask>>s&1 and solve(W,H,mask,s): st|=1<<s
        if st:
            imgs=[sum(1<<p[v] for v in range(N) if mask>>v&1) for p in ps]
            if min(imgs)==mask:
                pl.add(mask)
                if d.get(mask)!=st: bad+=1
    print(W,H,'brute canonical playable',len(pl),'file',len(d),'mismatch',bad, 'sets equal',pl==set(d))
# 2) Cangupa levels with only '.', '1', 'S'
P=json.load(open(R)); found=miss=tot=0
for p in P['packs']:
    W,H=p['width'],p['height']
    if (W,H) not in((3,3),(4,3),(4,4),(5,4),(5,5)):continue
    d=None
    for lv in p['levels']:
        g=''.join(lv['rows'])
        if set(g)-set('.1S'):continue
        tot+=1
        if d is None: d=load(W,H)
        mask=sum(1<<i for i,c in enumerate(g) if c!='.'); s=g.index('S')
        ps=syms(W,H); imgs=[(sum(1<<q[v] for v in range(W*H) if mask>>v&1),q[s]) for q in ps]
        ok=any(im in d and d[im]>>st&1 for im,st in imgs)
        found+=ok; miss+=not ok
print('cangupa common-only levels in range:',tot,'found playable in my data:',found,'missing:',miss)

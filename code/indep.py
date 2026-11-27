"""Independent (Python) re-check of the exhaustive search: all connected graphs on n vertices (geng -c, no degree
filter), exact chromatic number by backtracking over colorings, vertex-criticality, Hadwiger number via
connected pairwise-adjacent covering partitions (computed from set partitions generated independently).
Usage: python3 indep.py <n_lo> <n_hi> [res/mod]   (res/mod splits geng's output into mod parts, as in geng)."""
import sys, subprocess, itertools, networkx as nx
def chrom(G, nodes):
    nodes=list(nodes)
    if not nodes: return 0
    for k in range(1,len(nodes)+1):
        col={}
        def bt(i):
            if i==len(nodes): return True
            v=nodes[i]; used=set(col[u] for u in G[v] if u in col)
            for c in range(min(k, max(col.values(),default=-1)+2)):
                if c not in used:
                    col[v]=c
                    if bt(i+1): return True
                    del col[v]
            return False
        if bt(0): return k
def partitions_k(items,k):
    # set partitions of items into exactly k nonempty blocks
    if k==0:
        if not items: yield []
        return
    if len(items)<k: return
    first,rest=items[0],items[1:]
    for p in partitions_k(rest,k-1): yield [[first]]+p
    for p in partitions_k(rest,k):
        for i in range(len(p)): yield p[:i]+[[first]+p[i]]+p[i+1:]
def hasK(G,t):
    V=sorted(G.nodes())
    for p in partitions_k(V,t):
        if all(nx.is_connected(G.subgraph(B)) for B in p) and all(any(G.has_edge(a,b) for a in B for b in C) for B,C in itertools.combinations(p,2)):
            return True
    return False
def eta(G):
    t=1
    while t<G.number_of_nodes() and hasK(G,t+1): t+=1
    return t
part=sys.argv[3:4]
for n in range(int(sys.argv[1]),int(sys.argv[2])+1):
    r=subprocess.run(['geng','-cq',str(n)]+part,capture_output=True,text=True)
    if r.returncode!=0: sys.exit(f'geng failed for n={n}: {r.stderr}')
    out=r.stdout.split()
    vc=[]; ex=[]
    for g6 in out:
        G=nx.from_graph6_bytes(g6.encode())
        if G.number_of_edges()==n*(n-1)//2: continue
        k=chrom(G,G.nodes())
        if all(chrom(G,[u for u in G if u!=v])<k for v in G): vc.append(g6)
    for g6 in vc:
        G=nx.from_graph6_bytes(g6.encode()); e=eta(G); good=True
        for a,b in nx.non_edges(G):
            H=G.copy(); H.add_edge(a,b)
            if not hasK(H,e+1): good=False; break
        if good: ex.append((g6,e))
    print(n,*(['part']+part if part else []),'connected',len(out),'vertex-critical non-complete',len(vc),'examples',ex,flush=True)

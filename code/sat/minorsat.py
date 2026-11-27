"""Independent check: does graph G (graph6) have a K_t minor?  SAT encoding solved by CaDiCaL.
Branch sets need NOT cover V. Connectivity via parent pointers + order-encoded levels.
Usage: minorsat.py <graph6> <t> [cnf_out]   -> prints SAT + verified model, or UNSAT."""
import sys, subprocess, itertools, networkx as nx, tempfile, os
g6, t = sys.argv[1], int(sys.argv[2])
G = nx.from_graph6_bytes(g6.encode()); V = sorted(G.nodes()); n = len(V)
nv = 0; cl = []
def new():
    global nv; nv += 1; return nv
x = {(v,i): new() for v in V for i in range(t)}
r = {(v,i): new() for v in V for i in range(t)}
o = {(v,k): new() for v in V for k in range(1,n)}   # o[v,k] <=> level(v) >= k
for v in V:
    for i,j in itertools.combinations(range(t),2): cl.append([-x[v,i],-x[v,j]])
    for k in range(2,n): cl.append([-o[v,k], o[v,k-1]])
for i in range(t):
    cl.append([r[v,i] for v in V])                       # some root
    for v,w in itertools.combinations(V,2): cl.append([-r[v,i],-r[w,i]])
    for v in V:
        cl.append([-r[v,i], x[v,i]])
        for u in V:
            if u < v: cl.append([-r[v,i], -x[u,i]])        # root = min vertex of block (symmetry breaking)
        if i+1 < t:                                        # roots increasing across blocks
            cl.append([-r[v,i]] + [r[w,i+1] for w in V if w > v])
    # connectivity: non-root member has a parent neighbour in the same block with smaller level
    for v in V:
        ps = []
        for u in G[v]:
            p = new(); ps.append(p)
            cl.append([-p, x[u,i]])
            cl.append([-p, o[v,1]])
            for k in range(1,n-1): cl.append([-p, -o[u,k], o[v,k+1]])
            cl.append([-p, -o[u,n-1]])
        cl.append([-x[v,i], r[v,i]] + ps)
# adjacency between blocks
for i,j in itertools.combinations(range(t),2):
    ors = []
    for u,w in G.edges():
        for a,b in ((u,w),(w,u)):
            z = new(); ors.append(z); cl.append([-z, x[a,i]]); cl.append([-z, x[b,j]])
    cl.append(ors)
if len(sys.argv) > 3:
    cnf = sys.argv[3]
else:
    fd, cnf = tempfile.mkstemp(suffix='.cnf'); os.close(fd)
with open(cnf,'w') as f:
    f.write(f"p cnf {nv} {len(cl)}\n"); f.writelines(' '.join(map(str,c))+' 0\n' for c in cl)
args = ['cadical','-q',cnf]
if len(sys.argv) > 4: args += [sys.argv[4]]   # proof file
res = subprocess.run(args, capture_output=True, text=True).stdout
if len(sys.argv) <= 3: os.remove(cnf)
if 's SATISFIABLE' in res:
    lits = set(int(z) for line in res.splitlines() if line.startswith('v') for z in line.split()[1:])
    blocks = [[v for v in V if x[v,i] in lits] for i in range(t)]
    # verify model directly with networkx
    ok = all(len(B)>0 and nx.is_connected(G.subgraph(B)) for B in blocks)
    ok &= all(any(G.has_edge(a,b) for a in B for b in C) for B,C in itertools.combinations(blocks,2))
    ok &= len(set(sum(blocks,[]))) == sum(map(len,blocks))
    print('SAT', 'model-verified' if ok else 'MODEL-FAILED', blocks)
    sys.exit(0 if ok else 1)
elif 's UNSATISFIABLE' in res: print('UNSAT')
else: print('UNKNOWN', res[:200]); sys.exit(1)

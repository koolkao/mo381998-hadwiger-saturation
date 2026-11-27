// For each line "<graph6> <chi>" of a CONNECTED graph: compute eta(G) exactly (partitions of V into connected, pairwise
// adjacent blocks) and print ALL-INCREASE if every non-edge e has eta(G+e) > eta(G). nonedges = number of non-edges.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef unsigned int u32;
int n; u32 adj[32];
static void parse(char*s){ int N=s[0]-63; n=N; memset(adj,0,sizeof adj); char*p=s+1; int bit=0,val=0;
  for(int j=1;j<N;j++) for(int i=0;i<j;i++){ if(bit==0){val=(*p++)-63; bit=6;} bit--; if(val>>bit&1){adj[i]|=1u<<j; adj[j]|=1u<<i;} } }
static int connected(u32 m){ if(!m) return 0; u32 seen=m&(-m), fr=seen; while(fr){ u32 nf=0; for(u32 f=fr;f;f&=f-1){int v=__builtin_ctz(f); nf|=adj[v];} nf&=m&~seen; seen|=nf; fr=nf;} return seen==m; }
static u32 nbr(u32 m){ u32 r=0; for(;m;m&=m-1) r|=adj[__builtin_ctz(m)]; return r; }
u32 blk[32]; int target;
static int rec(int v,int nb){
  if(n-v < target-nb) return 0;
  if(v==n){ if(nb<target) return 0;
    for(int i=0;i<nb;i++) if(!connected(blk[i])) return 0;
    for(int i=0;i<nb;i++){ u32 N=nbr(blk[i]); for(int j=i+1;j<nb;j++) if(!(N&blk[j])) return 0; }
    return 1; }
  for(int i=0;i<nb;i++){ blk[i]|=1u<<v; if(rec(v+1,nb)) {blk[i]&=~(1u<<v); return 1;} blk[i]&=~(1u<<v); }
  if(nb<target){ blk[nb]=1u<<v; if(rec(v+1,nb+1)){blk[nb]=0; return 1;} blk[nb]=0; }
  return 0;
}
static int hasK(int t){ target=t; memset(blk,0,sizeof blk); return rec(0,0); }
int main(){ char line[256];
  while(fgets(line,sizeof line,stdin)){ char g[200]; int k; if(sscanf(line,"%s %d",g,&k)!=2) continue; parse(g);
    int eta=1; while(eta<n && hasK(eta+1)) eta++;
    int all=1, nne=0;
    for(int a=0;a<n;a++) for(int b=a+1;b<n;b++) if(!(adj[a]>>b&1)) nne++;
    // test the non-edges in order; stop at the first one that does not raise eta
    for(int a=0;a<n&&all;a++) for(int b=a+1;b<n&&all;b++) if(!(adj[a]>>b&1)){
      adj[a]|=1u<<b; adj[b]|=1u<<a; int up=hasK(eta+1); adj[a]&=~(1u<<b); adj[b]&=~(1u<<a); if(!up) all=0; }
    printf("%s chi=%d eta=%d nonedges=%d %s\n",g,k,eta,nne, all?"ALL-INCREASE":"-"); fflush(stdout);
  } }

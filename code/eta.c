// Read graph6 lines; print n and the Hadwiger number eta. Assumes CONNECTED input graphs (eta via partitions of V into
// t connected, pairwise adjacent blocks; a disconnected graph would be undercounted).
#include <stdio.h>
#include <string.h>
typedef unsigned int u32; int n; u32 adj[32];
static void parse(char*s){ int N=s[0]-63; n=N; memset(adj,0,sizeof adj); char*p=s+1; int bit=0,val=0;
  for(int j=1;j<N;j++) for(int i=0;i<j;i++){ if(bit==0){val=(*p++)-63; bit=6;} bit--; if(val>>bit&1){adj[i]|=1u<<j; adj[j]|=1u<<i;} } }
static int connected(u32 m){ if(!m) return 0; u32 seen=m&(-m), fr=seen; while(fr){ u32 nf=0; for(u32 f=fr;f;f&=f-1) nf|=adj[__builtin_ctz(f)]; nf&=m&~seen; seen|=nf; fr=nf;} return seen==m; }
static u32 nbr(u32 m){ u32 r=0; for(;m;m&=m-1) r|=adj[__builtin_ctz(m)]; return r; }
u32 blk[32]; int target;
static int rec(int v,int nb){
  if(n-v < target-nb) return 0;
  if(v==n){ for(int i=0;i<nb;i++) if(!connected(blk[i])) return 0;
    for(int i=0;i<nb;i++){ u32 N=nbr(blk[i]); for(int j=i+1;j<nb;j++) if(!(N&blk[j])) return 0; } return 1; }
  for(int i=0;i<nb;i++){ blk[i]|=1u<<v; int r=rec(v+1,nb); blk[i]&=~(1u<<v); if(r) return 1; }
  if(nb<target){ blk[nb]=1u<<v; int r=rec(v+1,nb+1); blk[nb]=0; if(r) return 1; }
  return 0; }
static int hasK(int t){ target=t; memset(blk,0,sizeof blk); return rec(0,0); }
int main(int argc,char**argv){ char line[256];
  while(fgets(line,sizeof line,stdin)){ char g[200]; sscanf(line,"%s",g); parse(g);
    int eta=1; while(eta<n && hasK(eta+1)) eta++;
    printf("n=%d eta=%d\n",n,eta); fflush(stdout);} }

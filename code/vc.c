// Read graph6 (n<=16) from stdin; print "<graph6> <chi>" for each non-complete vertex-critical graph
// (chi(G-v) < chi(G) for all v). Connectivity is NOT tested here: the input is geng -c -d2 (connected, min degree >= 2).
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
typedef unsigned int u32;
int n; u32 adj[32];
static int parse(char*s){ int N=s[0]-63; n=N; memset(adj,0,sizeof adj); char*p=s+1; int bit=0; int val=0;
  for(int j=1;j<N;j++) for(int i=0;i<j;i++){ if(bit==0){val=(*p++)-63; bit=6;} bit--; if(val>>bit&1){adj[i]|=1u<<j; adj[j]|=1u<<i;} } return N;}
// can color vertices in mask with k colors? backtracking
static int colorable(u32 mask,int k){
  // order vertices; simple DSATUR-less backtracking
  int ord[32],m=0; for(int v=0;v<n;v++) if(mask>>v&1) ord[m++]=v;
  int c[32]; for(int i=0;i<32;i++) c[i]=-1;
  int i=0; int maxc[33]; maxc[0]=-1;
  // iterative backtracking with symmetry breaking: color of ord[i] <= max used +1
  int cur[32]; for(int t=0;t<32;t++) cur[t]=-1;
  while(i>=0){
    if(i==m) return 1;
    int v=ord[i]; int lim = maxc[i]+1; if(lim>k-1) lim=k-1;
    int x=cur[i]+1; 
    for(;x<=lim;x++){ int ok=1; u32 nb=adj[v]&mask; for(int j=0;j<i;j++){ if((nb>>ord[j]&1) && c[ord[j]]==x){ok=0;break;} } if(ok)break; }
    if(x>lim){ cur[i]=-1; c[v]=-1; i--; continue; }
    cur[i]=x; c[v]=x; maxc[i+1]= x>maxc[i]?x:maxc[i]; i++; if(i<m) cur[i]=-1;
  }
  return 0;
}
static int chi(u32 mask){ int k=1; while(!colorable(mask,k)) k++; return k; }
int main(){ char line[256]; long cnt=0,tot=0;
  while(fgets(line,sizeof line,stdin)){ line[strcspn(line,"\n")]=0; parse(line); tot++;
    u32 all=(n==32)?0xffffffffu:((1u<<n)-1);
    int ne=0; for(int v=0;v<n;v++) ne+=__builtin_popcount(adj[v]); ne/=2; if(ne==n*(n-1)/2) continue;
    int k=chi(all); int mind=99; for(int v=0;v<n;v++){int d=__builtin_popcount(adj[v]); if(d<mind)mind=d;}
    if(mind<k-1) continue;
    int ok=1; for(int v=0;v<n&&ok;v++){ if(colorable(all&~(1u<<v),k-1)==0) ok=0; }
    if(ok){ printf("%s %d\n",line,k); cnt++; }
  }
  fprintf(stderr,"total %ld vertexcritical %ld\n",tot,cnt); }

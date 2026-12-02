// Enumerate all playable 1-visit boards (mask,start) for W x H, up to symmetry.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
typedef uint64_t u64;
static int W,H,N; static u64 nb[64]; static int perm[8][64]; static int nperm;
static int cnt1(u64 x){return __builtin_popcountll(x);}
static int dfs(int cur,u64 rem){ // rem = unvisited filled tiles
  if(!rem) return 1;
  // pruning
  int ends=0; u64 r=rem;
  while(r){int v=__builtin_ctzll(r); r&=r-1;
    int d=cnt1(nb[v]&(rem|(1ULL<<cur)));
    if(d==0) return 0; if(d==1){ if(++ends>1) return 0; } }
  u64 c=nb[cur]&rem;
  while(c){int v=__builtin_ctzll(c); c&=c-1; if(dfs(v,rem&~(1ULL<<v))) return 1;}
  return 0;
}
int main(int argc,char**argv){
  W=atoi(argv[1]);H=atoi(argv[2]);N=W*H; int kmin=argc>3?atoi(argv[3]):2;
  int part=argc>4?atoi(argv[4]):0, parts=argc>5?atoi(argv[5]):1;
  for(int y=0;y<H;y++)for(int x=0;x<W;x++){u64 m=0;int dx[4]={1,-1,0,0},dy[4]={0,0,1,-1};
    for(int d=0;d<4;d++)for(int s=1;s<=2;s++){int nx=x+dx[d]*s,ny=y+dy[d]*s;
      if(nx>=0&&nx<W&&ny>=0&&ny<H)m|=1ULL<<(ny*W+nx);} nb[y*W+x]=m;}
  // symmetries: identity, flipx, flipy, rot180, and if square the transposes
  for(int t=0;t<8;t++){ if(t>=4&&W!=H) break;
    for(int y=0;y<H;y++)for(int x=0;x<W;x++){int a=x,b=y;
      if(t&1)a=W-1-a; if(t&2)b=H-1-b; int nx,ny;
      if(t&4){nx=b;ny=a;} else {nx=a;ny=b;}
      perm[t][y*W+x]=ny*W+nx;} nperm=(W==H)?8:4;}
  FILE*out=fopen(argv[6],"w"); long long pm=0,ps=0,total=0, byk[64]={0};
  for(u64 mask=part;mask<(1ULL<<N);mask+=parts){
    int k=cnt1(mask); if(k<kmin) continue;
    // canonical mask check: mask must be minimal among images
    u64 imgs[8]; int skip=0;
    for(int t=0;t<nperm;t++){u64 im=0,m=mask;while(m){int v=__builtin_ctzll(m);m&=m-1;im|=1ULL<<perm[t][v];} imgs[t]=im; if(im<mask){skip=1;break;}}
    if(skip) continue;
    u64 starts=0; u64 m=mask;
    while(m){int s=__builtin_ctzll(m);m&=m-1;
      total++;
      if(dfs(s,mask&~(1ULL<<s))){ps++;starts|=1ULL<<s;byk[k]++;}
    }
    if(starts){pm++; fprintf(out,"%llx,%llx\n",(unsigned long long)mask,(unsigned long long)starts);}
  }
  fclose(out);
  printf("%dx%d kmin=%d part %d/%d: playable_masks=%lld playable_(mask,start)=%lld checked=%lld\n",W,H,kmin,part,parts,pm,ps,total);
  for(int k=0;k<=N;k++) if(byk[k]) printf(" k=%d:%lld",k,byk[k]); printf("\n");
}

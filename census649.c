// Exact census: first n in [lo,hi) with (P(n),P(n+1))=(p,q), primes p,q<=1000.
// Segmented trial division by primes <= sqrt(hi). Checkpoint: output file written at end of shard; progress to stderr per segment block.
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <math.h>
static int primes[100000]; static int npr;
static int pidx[1001];
int main(int argc,char**argv){
 if(argc<4){fprintf(stderr,"usage: lo hi outfile\n");return 2;}
 uint64_t lo=strtoull(argv[1],0,10), hi=strtoull(argv[2],0,10);
 const char*out=argv[3];
 uint64_t LIM=(uint64_t)sqrt((double)hi)+2; if(LIM<1000)LIM=1000;
 char*comp=calloc(LIM+1,1);
 for(uint64_t i=2;i<=LIM;i++) if(!comp[i]){primes[npr++]=(int)i; if(i*i<=LIM) for(uint64_t j=i*i;j<=LIM;j+=i) comp[j]=1;}
 memset(pidx,-1,sizeof pidx); int np1000=0;
 for(int i=0;i<npr&&primes[i]<=1000;i++) pidx[primes[i]]=np1000++;
 // first[np1000][np1000], 0=unseen (n>=2)
 uint64_t*first=calloc((size_t)np1000*np1000,sizeof(uint64_t));
 uint64_t cntboth=0, cnt=0;
 const uint64_t SEG=5000000;
 uint32_t*rem=malloc((SEG+2)*sizeof(uint32_t)); // rem fits: n<=1e10 needs 64? use uint64 below
 uint64_t*rem64=malloc((SEG+2)*sizeof(uint64_t));
 uint32_t*gpf=malloc((SEG+2)*sizeof(uint32_t));
 (void)rem;
 for(uint64_t base=lo;base<hi;base+=SEG){
   uint64_t top=base+SEG; if(top>hi)top=hi;
   uint64_t m=(top-base)+1; // values base..top inclusive (need P(top) for n=top-1? n<hi, n+1<=hi; segment n in [base,top), values base..top)
   for(uint64_t i=0;i<m;i++){rem64[i]=base+i; gpf[i]=1;}
   for(int pi=0;pi<npr;pi++){
     uint64_t p=primes[pi]; if(p*p>hi && p>1000) { /* still need divide? if p>sqrt(hi), rem prime handled */ break; }
     uint64_t start=(base+p-1)/p*p; if(start<p*p && start==p) {} // include p itself: rem=p -> divide once gpf=p
     for(uint64_t x=start;x<=top;x+=p){
       uint64_t i=x-base;
       if(rem64[i]%p==0){ gpf[i]=(uint32_t)p; while(rem64[i]%p==0) rem64[i]/=p; }
     }
   }
   for(uint64_t i=0;i<m;i++) if(rem64[i]>1) gpf[i]=(uint32_t)rem64[i];
   // n=base..top-1, need base>=2
   for(uint64_t n=base;n<top;n++){
     if(n<2) continue;
     cnt++;
     uint32_t p=gpf[n-base], q=gpf[n-base+1];
     if(p<=1000&&q<=1000){
       cntboth++;
       int a=pidx[p],b=pidx[q];
       if(a>=0&&b>=0&&!first[(size_t)a*np1000+b]) first[(size_t)a*np1000+b]=n;
     }
   }
   if(((base-lo)/SEG)%20==0) fprintf(stderr,"shard %llu..%llu at %llu cntboth=%llu\n",(unsigned long long)lo,(unsigned long long)hi,(unsigned long long)base,(unsigned long long)cntboth);
 }
 FILE*f=fopen(out,"w"); if(!f)return 3;
 fprintf(f,"# lo=%llu hi=%llu cnt=%llu cntboth_le1000=%llu np1000=%d\n",(unsigned long long)lo,(unsigned long long)hi,(unsigned long long)cnt,(unsigned long long)cntboth,np1000);
 for(int a=0;a<np1000;a++)for(int b=0;b<np1000;b++){
   uint64_t v=first[(size_t)a*np1000+b];
   if(v) fprintf(f,"%d %d %llu\n",primes[a],primes[b],(unsigned long long)v);
 }
 fclose(f);
 fprintf(stderr,"done %llu..%llu cntboth=%llu\n",(unsigned long long)lo,(unsigned long long)hi,(unsigned long long)cntboth);
 return 0;
}

// Exact census of squarefree gaps up to N (default 10^11).
// Segmented sieve: periodic pattern for p=2,3,5,7 (period 44100=2^2*3^2*5^2*7^2),
// then mark multiples of p^2 for primes p>=11.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <math.h>
static long long gapcnt[64], firstocc[64];
static long long count_, maxgap, maxat, exceed, lastex;
static double best; static long long bests, bestg;
// top ratios
static double topr[20]; static long long tops[20], topg[20];
static void addtop(double r,long long s,long long g){
  int i=19; if(r<=topr[19]) return;
  while(i>0 && topr[i-1]<r){topr[i]=topr[i-1];tops[i]=tops[i-1];topg[i]=topg[i-1];i--;}
  topr[i]=r;tops[i]=s;topg[i]=g;
}
int main(int argc,char**argv){
 long long N = argc>1? atoll(argv[1]) : 100000000000LL;
 long long SEG=44100LL*2000;
 int lim=(int)sqrt((double)N)+1;
 char *comp=calloc(lim+1,1); int *primes=malloc(sizeof(int)*(lim+1)); int np=0;
 for(int i=2;i<=lim;i++) if(!comp[i]){primes[np++]=i; if((long long)i*i<=lim) for(int j=i*i;j<=lim;j+=i) comp[j]=1;}
 unsigned char *pat=malloc(44100); memset(pat,1,44100);
 long long small[]={4,9,25,49};
 for(int i=0;i<4;i++) for(long long m=0;m<44100;m+=small[i]) pat[m]=0;
 unsigned char *seg=malloc(SEG);
 long long prev=0;
 const double C=M_PI*M_PI/6.0;
 long long cps[]={1000000LL,10000000LL,100000000LL,1000000000LL,10000000000LL,100000000000LL};
 int ncp=6, cpi=0;
 printf("checkpoint,count,maxgap,maxgap_at,best_ratio,best_s,best_gap,exceed_count,last_exceed_s\n");
 for(long long lo=1;lo<=N;lo+=SEG){
   long long hi=lo+SEG-1; if(hi>N)hi=N; long long len=hi-lo+1;
   long long off=lo%44100, done=0;
   while(done<len){ long long chunk=44100-off; if(chunk>len-done)chunk=len-done;
     memcpy(seg+done,pat+off,chunk); done+=chunk; off=0; }
   for(int i=0;i<np;i++){ long long p=primes[i]; if(p<11) continue; long long q=p*p;
     long long start=(lo+q-1)/q*q; for(long long m=start;m<=hi;m+=q) seg[m-lo]=0; }
   for(long long i=0;i<len;i++) if(seg[i]){ long long m=lo+i;
     while(cpi<ncp && cps[cpi]<m && cps[cpi]<=N){
       printf("%lld,%lld,%lld,%lld,%.12f,%lld,%lld,%lld,%lld\n",cps[cpi],count_,maxgap,maxat,best,bests,bestg,exceed,lastex);
       cpi++; }
     count_++;
     if(prev){ long long g=m-prev;
       if(g<64){ gapcnt[g]++; if(!firstocc[g]) firstocc[g]=prev; }
       if(g>maxgap){maxgap=g;maxat=prev;}
       if(prev>16 && g>=6){ double r=g*log(log((double)prev))/log((double)prev);
         addtop(r,prev,g);
         if(r>best){best=r;bests=prev;bestg=g;}
         if(r>C){exceed++;lastex=prev;} } }
     prev=m; }
 }
 while(cpi<ncp && cps[cpi]<=N){
   printf("%lld,%lld,%lld,%lld,%.12f,%lld,%lld,%lld,%lld\n",cps[cpi],count_,maxgap,maxat,best,bests,bestg,exceed,lastex); cpi++; }
 printf("FINAL N=%lld count=%lld maxgap=%lld maxgap_at=%lld best_ratio=%.12f best_s=%lld best_gap=%lld exceed=%lld last_exceed=%lld\n",
        N,count_,maxgap,maxat,best,bests,bestg,exceed,lastex);
 printf("gap,count,first_occurrence_s\n");
 for(int g=1;g<64;g++) if(gapcnt[g]) printf("%d,%lld,%lld\n",g,gapcnt[g],firstocc[g]);
 printf("top_ratio,s,gap\n");
 for(int i=0;i<20;i++) if(topr[i]>0) printf("%.12f,%lld,%lld\n",topr[i],tops[i],topg[i]);
 return 0;
}

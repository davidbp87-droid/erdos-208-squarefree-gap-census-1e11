// Independent second implementation: plain segmented sieve, no periodic pattern.
// Marks multiples of p^2 for every prime p. Usage: verify208b N
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
int main(int argc,char**argv){
 long long N=atoll(argv[1]); long long SEG=50000000LL;
 int lim=(int)sqrt((double)N)+1;
 char *comp=calloc(lim+1,1); int *primes=malloc(sizeof(int)*(lim+1)); int np=0;
 for(int i=2;i<=lim;i++) if(!comp[i]){primes[np++]=i; if((long long)i*i<=lim) for(int j=i*i;j<=lim;j+=i) comp[j]=1;}
 unsigned char *seg=malloc(SEG);
 long long prev=0,count=0,maxgap=0,maxat=0,gapcnt[64]={0},exceed=0,lastex=0;
 double best=0; long long bests=0,bestg=0; const double C=M_PI*M_PI/6.0;
 for(long long lo=1;lo<=N;lo+=SEG){
   long long hi=lo+SEG-1; if(hi>N)hi=N; long long len=hi-lo+1;
   memset(seg,1,len);
   for(int i=0;i<np;i++){ long long p=primes[i],q=p*p;
     long long start=(lo+q-1)/q*q; for(long long m=start;m<=hi;m+=q) seg[m-lo]=0; }
   for(long long i=0;i<len;i++) if(seg[i]){ long long m=lo+i; count++;
     if(prev){ long long g=m-prev; if(g<64)gapcnt[g]++;
       if(g>maxgap){maxgap=g;maxat=prev;}
       if(prev>16&&g>=6){ double r=g*log(log((double)prev))/log((double)prev);
         if(r>best){best=r;bests=prev;bestg=g;} if(r>C){exceed++;lastex=prev;} } }
     prev=m; }
 }
 printf("N=%lld count=%lld maxgap=%lld maxgap_at=%lld best_ratio=%.12f best_s=%lld best_gap=%lld exceed=%lld last_exceed=%lld\n",
        N,count,maxgap,maxat,best,bests,bestg,exceed,lastex);
 for(int g=1;g<64;g++) if(gapcnt[g]) printf("gap %d %lld\n",g,gapcnt[g]);
 return 0;
}

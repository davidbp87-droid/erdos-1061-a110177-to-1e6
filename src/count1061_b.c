// Independent second implementation: sigma via multiplicative sieve (spf),
// loops over b<a? No: ordered pairs via n,k with sigma directly, OpenMP over n.
// Usage: count1061_b N OUTFILE ; binary uint32 a[0..N].
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
int main(int argc,char**argv){
 if(argc!=3){fprintf(stderr,"usage: %s N OUTFILE\n",argv[0]);return 2;}
 int N=atoi(argv[1]);
 uint32_t *sig=calloc(N+1,sizeof(uint32_t));
 sig[1]=1;
 int *primes=malloc((N/10+100)*sizeof(int)); int pc=0;
 char *comp=calloc(N+1,1);
 // linear sieve for sigma: sig[p^e]=1+p+...+p^e stored via exponent arrays
 int *expv=calloc(N+1,sizeof(int)); uint32_t *powsum=calloc(N+1,sizeof(uint32_t));
 powsum[1]=1;
 for(int i=2;i<=N;i++){
   if(!comp[i]){primes[pc++]=i;expv[i]=1;powsum[i]=1+i;sig[i]=1+i;}
   for(int j=0;j<pc;j++){
     long long v=1LL*i*primes[j]; if(v>N)break; comp[v]=1;
     if(i%primes[j]==0){expv[v]=expv[i]+1;powsum[v]=powsum[i]*primes[j]+1;sig[v]=sig[i]/powsum[i]*powsum[v];break;}
     else{expv[v]=1;powsum[v]=1+primes[j];sig[v]=sig[i]*(1+primes[j]);}
   }
 }
 uint32_t *a=calloc(N+1,sizeof(uint32_t));
 #pragma omp parallel for schedule(dynamic,64)
 for(int n=2;n<=N;n++){
   uint32_t sn=sig[n]; uint32_t c=0;
   for(int k=1;k<n;k++) if(sig[k]+sig[n-k]==sn) c++;
   a[n]=c;
 }
 FILE*f=fopen(argv[2],"wb"); fwrite(a,sizeof(uint32_t),N+1,f); fclose(f);
 long long tot=0; for(int i=0;i<=N;i++)tot+=a[i];
 printf("B N=%d total=%lld sig1000000=%u\n",N,tot,N>=1000000?sig[1000000]:0);
 return 0;
}

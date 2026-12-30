// Exact A110177 counts a(n)=#{1<=k<n: sigma(k)+sigma(n-k)=sigma(n)}, n<=N.
// Equivalent with s(m)=sigma(m)-m: s(k)+s(n-k)=s(n).
// Enumerates unordered pairs a<b, a+b<=N (contribute 2) and a=b (contribute 1).
// Usage: count1061 N A_LO A_HI OUTFILE   (a in [A_LO,A_HI), a<b pairs only;
//        diagonal handled when A_LO==1 in a separate pass by caller flag file)
// Output: binary uint32 counts[0..N] for this a-range (diagonal excluded).
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#ifdef _OPENMP
#include <omp.h>
#endif
int main(int argc,char**argv){
 if(argc!=5){fprintf(stderr,"usage: %s N A_LO A_HI OUTFILE\n",argv[0]);return 2;}
 int N=atoi(argv[1]), alo=atoi(argv[2]), ahi=atoi(argv[3]); if(ahi>N)ahi=N;
 uint32_t *s=calloc(N+1,sizeof(uint32_t));
 // sigma sieve: s[m]=sum of proper divisors
 for(int d=1;d<=N/2;d++) for(int m=2*d;m<=N;m+=d) s[m]+=d;
 uint32_t *cnt=calloc(N+1,sizeof(uint32_t));
 #pragma omp parallel
 {
  uint32_t *loc=calloc(N+1,sizeof(uint32_t));
  #pragma omp for schedule(dynamic,32)
  for(int a=alo;a<ahi;a++){
    uint32_t sa=s[a];
    int bmax=N-a;
    if(bmax<=a) continue;
    const uint32_t *sb=s+a+1;
    const uint32_t *sn=s+2*a+1;
    for(int b=a+1;b<=bmax;b++){
      if(sn[b-a-1]==sa+sb[b-a-1]) loc[a+b]+=2;
    }
  }
  #pragma omp critical
  { for(int i=0;i<=N;i++) cnt[i]+=loc[i]; }
  free(loc);
 }
 FILE*f=fopen(argv[4],"wb"); if(!f){perror("fopen");return 1;}
 fwrite(cnt,sizeof(uint32_t),N+1,f); fclose(f);
 long long tot=0; for(int i=0;i<=N;i++) tot+=cnt[i];
 printf("N=%d a=[%d,%d) pair-contributions=%lld\n",N,alo,ahi,tot);
 return 0;
}

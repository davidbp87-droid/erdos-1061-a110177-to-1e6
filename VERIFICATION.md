# Verification log, 2026-12-30

Main computation: src/count1061.c (s(m)=sigma(m)-m by proper-divisor sieve,
a<b pairs in 20 checkpointed a-blocks, diagonal checked separately: none),
N=10^6, nice -n 10, OpenMP 4 threads. S(10^6)=8887844.
sha256(data/a110177_upto_1e6.bin) =
751413c449c395e8e250cb6d2aa92b418cf7fcc0fdbbfea04a79915edd9fc3b7

Adversarial checks, all passed:
1. Independent second implementation src/count1061_b.c (sigma by linear
   multiplicative sieve; direct n,k loops on sigma(k)+sigma(n-k)=sigma(n),
   ordered pairs, no s() reduction, no a<b symmetrisation): full range
   N=10^6, output byte-identical to the main table (cmp clean), total
   8887844, sigma(10^6)=2480437.
2. verify.py: brute a(n) n<=3000 from sigma definition; OEIS A110177 prefix
   n=1..20; checkpoint sums S(1000..10^6); max 748 at 592670; all a(n) even;
   hash; negative control (single flipped byte rejected by hash check).
3. Record values recomputed by direct Python brute force:
   a(592670)=748, a(373002)=126, a(349928)=92.
4. run_tests.sh: verify.py + small recomputation n<=20000 with the main
   program + sha256sum -c. Clean-copy run in a fresh directory: PASS.

Not checked: OEIS entry-page Links (see NOVELTY.md gaps); no asymptotic
statement is made, so Li's resolution is neither used nor audited.

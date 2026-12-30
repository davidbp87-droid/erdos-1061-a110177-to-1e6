# Erdos #1061: exact a(n) (OEIS A110177) for n <= 10^6

Erdos problem #1061 asks how many positive integer pairs (a,b) satisfy
sigma(a)+sigma(b)=sigma(a+b) with a+b<=x, and whether that count S(x) is
asymptotic to cx. (The asymptotic question is claimed resolved in the
negative by Eric Li, arXiv:2606.25849: S(x)/(x(log x)^R)->infinity for
every R. This package makes no asymptotic claim and does not touch that
resolution.)

## Result (finite partial, exact)

a(n) = #{1<=k<n : sigma(k)+sigma(n-k)=sigma(n)} computed exactly for every
n <= 10^6. The OEIS A110177 b-file previously covered n<=16384
(Karttunen, 2023-02-20); this extends the index range by a factor 61.

S(x) = sum_{n<=x} a(n) (ordered pairs):

| x | S(x) | S(x)/x |
|---|---|---|
| 1000 | 1620 | 1.620 |
| 10000 | 30012 | 3.001 |
| 16384 | 55694 | 3.399 |
| 100000 | 529922 | 5.299 |
| 200000 | 1243570 | 6.218 |
| 500000 | 3819320 | 7.639 |
| 1000000 | 8887844 | 8.888 |

Max a(n) for n<=10^6 is 748 at n=592670=2*5*13*47*97 (sigma(n)=1185408,
abundancy just over 2); next largest is 172 at n=921320. a(n)=0 for
282793 values of n<=10^6. There is no diagonal solution a=b
(s(2a)=2s(a) has no solution with 2a<=10^6), so every a(n) is even.

## Method

With s(m)=sigma(m)-m, the equation is s(a)+s(b)=s(a+b). s is computed by
proper-divisor sieve; unordered pairs a<b, a+b<=10^6 are enumerated in 20
checkpointed blocks of a (src/count1061.c, OpenMP), each contributing 2 to
a(a+b); the diagonal is checked separately (none). Exact integer
arithmetic throughout (uint32).

## Verification (adversarial)

- Independent second implementation src/count1061_b.c: sigma by linear
  (multiplicative) sieve, direct n,k loops with the original sigma
  equation; full-range output compared byte-for-byte (see VERIFICATION.md).
- verify.py (stdlib): brute a(n) for n<=3000 from the sigma definition,
  OEIS prefix, checkpoint sums, max, evenness, hash; negative control
  (tampered byte rejected).
- Suspicious record values (748 at 592670, 126 at 373002) recomputed by
  direct Python brute force.
- run_tests.sh reruns verify.py, a small recomputation n<=20000, and
  sha256sum -c SHA256SUMS. Clean-copy tested in a fresh directory.

## Files

- data/b110177_extended.txt.gz: "n a(n)" for n=1..10^6 (b-file format).
- data/a110177_upto_1e6.bin: uint32 little-endian a[0..10^6].
- results/S_table.tsv, results/summary.json (records, max, hash).
- NOVELTY.md, SUBMISSION.md, VERIFICATION.md, SHA256SUMS.

## Disclosure

Prepared with Muse Spark 1.3 under the authorisation of David Balsa
<davidbp87@gmail.com>, who authorised the work and did not personally
check the mathematics. Consent to submit: yes. No peer review.

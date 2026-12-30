Subject: Submission on Erdos #1061 — PARTIAL — exact a(n) (OEIS A110177) to 10^6, S(10^6)=8887844

Repository: https://github.com/davidbp87-droid/erdos-1061-a110177-to-1e6

Claim (partial result: exact finite table). For Erdos #1061 let
a(n) = #{1<=k<n : sigma(k)+sigma(n-k)=sigma(n)} (OEIS A110177) and
S(x)=sum_{n<=x} a(n), the number of ordered positive pairs (a,b), a+b<=x,
with sigma(a)+sigma(b)=sigma(a+b). We compute a(n) exactly for every
n<=10^6, extending the OEIS b-file range (n<=16384, Karttunen 2023) by a
factor 61. Exact values: S(16384)=55694, S(100000)=529922,
S(500000)=3819320, S(1000000)=8887844 (S(x)/x = 3.399, 5.299, 7.639,
8.888). Max a(n)=748 at n=592670; no diagonal solution a=b with a+b<=10^6.
Full table in data/ (b-file format and binary), code and verifier in repo.

Scope: finite table only. The asymptotic question is claimed resolved in
the negative by Eric Li (arXiv:2606.25849); we make no asymptotic claim and
do not audit that proof. Novelty is claimed only for the exact table
beyond n=16384, as far as OEIS/EPAD/Zenodo/GitHub searches on 2026-12-30
show (gaps in NOVELTY.md; negative search is not a priority proof).

Verification: two independent implementations (s=sigma-id pair
enumeration vs linear-sieve sigma with direct n,k loops) agree
byte-for-byte on the full range; stdlib verifier brute-checks n<=3000,
OEIS prefix, checkpoints, max, with negative control; clean-copy tested.

Tools/disclosure: prepared with Muse Spark 1.3 under the authorisation of
David Balsa <davidbp87@gmail.com>, who authorised the work and did not
personally check the mathematics. Consent to submit: yes. No peer review.
MIT license.

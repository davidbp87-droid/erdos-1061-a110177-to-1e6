# Novelty check, 2026-12-30 (before computing and refreshed before publishing)

Claim: exact a(n) = #{1<=k<n : sigma(k)+sigma(n-k)=sigma(n)} for every
n <= 10^6 (OEIS A110177), hence exact S(x)=sum_{n<=x} a(n) at the stated
checkpoints, for Erdos problem #1061. No asymptotic claim.

- OEIS A110177 b-file read directly 2026-12-30: computed by Antti Karttunen,
  2023-02-20, n=1..16384 only (program in b-file header). Our table extends
  the index range by a factor 61. GAP: the OEIS entry page / Links section
  was not retrieved directly (search returned only the b-file); entry-level
  comments beyond the b-file header are unchecked.
- teorth/erdosproblems data/problems.yaml (read 2026-12-30): #1061 open,
  no prize, OEIS A110177. Note the asymptotic question is claimed resolved
  in the negative by Eric Li (arXiv:2606.25849, June 2026;
  S(x)/(x(log x)^R)->infinity for every R), cited in December 2026 Zenodo
  notes; teorth still lists it open. We claim no part of that resolution.
- EPAD (erdosproblemaday.com) December 2026: searches for #1061 submissions
  found none with a finite a(n)/S(x) table (search 2026-12-30). GAP: forum
  not read in full.
- Zenodo December 2026: three Yi Yu notes on #1061 (1 Dec 2026, records
  24704132, 24714726, 24714732) on fixed-ratio/ray structure; no exact
  a(n) table to 10^6 in their abstracts. GAP: Zenodo/DataCite API not
  queried exhaustively; web search only.
- GitHub: web search "erdos-1061" found no repository with an a(n) table
  beyond the OEIS range. GAP: code search not exhaustive.
- Own repositories: 570 repos under davidbp87-droid checked 2026-12-30,
  none for #1061.

Negative search is not a priority proof. Novelty is claimed only for the
exact table a(n), n<=10^6, and the derived S(x) checkpoint values, as far
as the sources above show.

Refresh before publishing (2026-12-30, after computation): repeated OEIS
A110177 and EPAD #1061 searches; no larger a(n) table found. An independent
review of Li's proof (erdosproblems.ai, 22 Dec 2026) reports PASS /
refutation-failed for the negative resolution; consistent with our framing
(finite table only, no asymptotic claim).

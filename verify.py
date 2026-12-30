#!/usr/bin/env python3
"""Stdlib verifier: recomputes sigma by divisor sieve, brute a(n) n<=3000,
checks stored table prefix, checkpoints, max/records, hash; negative controls."""
import struct, json, hashlib, sys
N=1000000
raw=open('data/a110177_upto_1e6.bin','rb').read()
assert len(raw)==4*(N+1)
a=list(struct.unpack(f'<{N+1}I',raw))
summary=json.load(open('results/summary.json'))
assert hashlib.sha256(raw).hexdigest()==summary['sha256_bin'], 'hash mismatch'
M=3000
sig=[0]*(M+1)
for d in range(1,M+1):
    for m in range(d,M+1,d): sig[m]+=d
for n in range(1,M+1):
    brute=sum(1 for k in range(1,n) if sig[k]+sig[n-k]==sig[n])
    assert brute==a[n], (n,brute,a[n])
# OEIS A110177 b-file first terms (Karttunen 2023, n=1..16384)
assert a[1:21]==[0,0,2,0,0,0,0,2,2,2,0,0,0,0,2,0,0,0,0,2]
run=0; checks={int(k):v for k,v in summary['S'].items()}
for n in range(1,N+1):
    run+=a[n]
    if n in checks: assert run==checks[n], (n,run,checks[n])
mx=max(a[1:]); assert mx==summary['max_a'] and a.index(mx)==summary['argmax_a']
assert all(v%2==0 for v in a[1:]), 'a(n) must be even (a!=b always in range)'
# negative controls
bad=bytearray(raw); bad[400]^=1
assert hashlib.sha256(bytes(bad)).hexdigest()!=summary['sha256_bin']
print(f"PASS brute n<={M}, checkpoints {sorted(checks)}, max a(n)={mx} at n={a.index(mx)}, S(10^6)={run}")

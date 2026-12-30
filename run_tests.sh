#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 verify.py
# small exact recomputation with the main program, compared to stored table
gcc -O2 -fopenmp -o /tmp/count1061_test src/count1061.c
OMP_NUM_THREADS=2 nice -n 10 /tmp/count1061_test 20000 1 10000 /tmp/c20k.bin
python3 - << 'PY'
import struct
c=struct.unpack('<20001I',open('/tmp/c20k.bin','rb').read())
a=struct.unpack('<1000001I',open('data/a110177_upto_1e6.bin','rb').read())
# diagonal a=b has no solutions in range (checked in summary), so pair counts = a(n)
assert list(c[1:20001])==list(a[1:20001]), 'small recomputation mismatch'
print('PASS small recomputation n<=20000')
PY
sha256sum -c SHA256SUMS

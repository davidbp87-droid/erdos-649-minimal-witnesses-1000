#!/bin/sh
set -e
cd "$(dirname "$0")"
gcc -O2 -o census649 census649.c -lm
./census649 2 1000000 small_check.txt 2>/dev/null
python3 - << 'PY'
tab={}
for line in open('table.tsv'):
 if line.startswith('#'): continue
 p,q,n=map(int,line.split())
 if n<1000000: tab[(p,q)]=n
small={}
for line in open('small_check.txt'):
 if line.startswith('#'): continue
 p,q,n=map(int,line.split()); small[(p,q)]=n
assert tab==small, (len(tab),len(small))
print('small-range rerun matches table:',len(small),'pairs')
PY
rm -f small_check.txt census649
python3 verify.py

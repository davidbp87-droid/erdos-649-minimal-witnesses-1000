#!/usr/bin/env python3
# Independent second implementation on a subrange: mark largest prime factor
# <=100000 by sieve marking (no division), remainder>1 is prime.
import sys
from math import isqrt
lo,hi=int(sys.argv[1]),int(sys.argv[2])
def primes_upto(N):
 s=bytearray(b"\x01")*(N+1); s[0:2]=b"\x00\x00"
 for i in range(2,isqrt(N)+1):
  if s[i]: s[i*i::i]=b"\x00"*len(s[i*i::i])
 return [i for i in range(N+1) if s[i]]
m=hi-lo+1
rem=list(range(lo,hi+1)); g=[1]*m
for p in primes_upto(100000):
 start=(lo+p-1)//p*p
 for x in range(start,hi+1,p):
  i=x-lo; g[i]=p
  while rem[i]%p==0: rem[i]//=p
for i in range(m):
 if rem[i]>1: g[i]=rem[i]
first={}
for n in range(lo,hi):
 p,q=g[n-lo],g[n-lo+1]
 if p<=1000 and q<=1000 and (p,q) not in first: first[(p,q)]=n
for (p,q),n in sorted(first.items()): print(p,q,n)
print("# pairs",len(first),file=sys.stderr)

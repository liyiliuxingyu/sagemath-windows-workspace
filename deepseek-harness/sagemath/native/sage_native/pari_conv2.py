from sage.libs.pari import pari
from sage.rings.integer import Integer
n = 2**127-1
N = Integer(n)
a = pari(n); b = pari(N)
print('pari(python int) == pari(str):', a == pari(str(n)))
print('pari(Integer) value:', b)
print('pari(Integer) == pari(str):', b == pari(str(n)))
print('pari(Integer) int:', int(b) if b == b else '?')
print('str(b):', str(b)[:40])
print('isprime(pari(Integer)):', pari.isprime(b))
print('small: pari(Integer(12345)):', pari(Integer(12345)))
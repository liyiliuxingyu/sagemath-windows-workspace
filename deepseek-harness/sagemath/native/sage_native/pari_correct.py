from sage.all import *
from sage.libs.pari import pari
from sage.arith.misc import is_prime, factor
from sage.rings.integer import Integer
print('--- sage PARI correctness ---')
for n in [2**31-1, 2**61-1, 2**127-1]:
    N = Integer(n)
    print('bits', n.bit_length(), 'is_prime:', is_prime(N), 'pari.isprime:', pari.isprime(pari(N)), 'N.is_prime:', N.is_prime())
print('factor:', factor(20241234))
print('pari(2^127-1) eq:', pari(2**127-1) == pari(str(2**127-1)))
print('int(pari(2^127-1)):', int(pari(2**127-1)) == 2**127-1)
print('pari(5):', pari(5))
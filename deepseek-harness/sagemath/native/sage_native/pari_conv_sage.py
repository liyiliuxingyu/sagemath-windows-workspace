from cypari2 import Pari
p = Pari()
print('cypari2 p(5):', p(5), 'p(2^127-1) ok:', p(2**127-1) == p('2^127-1'))
print('cypari2 isprime:', p.isprime(p(2**127-1)))
print('cypari2 hex(2^127-1):', hex(p(2**127-1))[:20])
print('cypari2 oct(255):', oct(p(255)))
print('cypari2 int(2^127-1) roundtrip:', int(p(2**127-1)) == 2**127-1)
print('--- sage ---')
from sage.all import *
from sage.libs.pari import pari
from sage.arith.misc import is_prime, factor
from sage.rings.integer import Integer
for n in [2**31-1, 2**61-1, 2**89-1, 2**127-1]:
    N = Integer(n)
    print('bits', n.bit_length(), 'is_prime:', is_prime(N), 'pari.isprime:', pari.isprime(pari(N)), 'N.is_prime:', N.is_prime())
print('factor(20241234):', factor(20241234))
print('int(pari(2^127-1)):', int(pari(2**127-1)) == 2**127-1)
print('pari(2^127-1) == pari(str):', pari(2**127-1) == pari(str(2**127-1)))
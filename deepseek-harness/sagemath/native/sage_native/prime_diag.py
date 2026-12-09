from sage.all import *
from sage.libs.pari import pari
from sage.arith.misc import is_prime, factor
from sage.rings.integer import Integer
def p(*a): print(*a, flush=True)
for n in [(2**31-1), (2**61-1), (2**89-1), (2**127-1)]:
    N = Integer(n)
    p('n bits', n.bit_length(), 'is_prime', is_prime(N), 'pari.isprime', pari.isprime(pari(N)), 'N.is_prime()', N.is_prime())
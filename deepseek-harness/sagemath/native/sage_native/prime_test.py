from sage.all import *
from sage.libs.pari import pari
from sage.arith.misc import is_prime
from sage.rings.integer import Integer
n = Integer(2**127 - 1)
print('n.is_prime():', n.is_prime())
print('is_prime(n):', is_prime(n))
print('pari.isprime(n):', pari.isprime(pari(n)))
print('is_prime(101):', is_prime(101), 'is_prime(15):', is_prime(15), 'is_prime(2):', is_prime(2))
print('n.factor()...skip')
print('next_prime(100):', Integer(100).next_prime())
print('is_prime(1000003):', is_prime(1000003))
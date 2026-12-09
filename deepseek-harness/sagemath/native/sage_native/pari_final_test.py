import sys
from sage.all import *
from sage.libs.pari import pari
from sage.arith.misc import is_prime, factor
from sage.rings.number_field.number_field import NumberField
from sage.rings.polynomial.polynomial_ring_constructor import PolynomialRing
from sage.rings.integer import Integer
def p(*a): print(*a, flush=True)
p('is_prime(2^61-1):', is_prime(2**61-1))
p('is_prime(2^127-1):', is_prime(2**127-1))
p('is_prime(2^31-1):', is_prime(2**31-1), 'is_prime(15):', is_prime(15))
p('factor(20241234):', factor(20241234))
R = PolynomialRing(ZZ, 'x'); x = R.gen()
p('factor ZZ:', factor(x**4-1))
K = NumberField(x**2 - 5, 'a')
p('K:', K, 'disc:', K.discriminant())
p('K basis:', K.integral_basis())
p('K units:', K.unit_group())
p('norm(a+1):', (K.gen()+1).norm())
p('pari zeta:', pari('zeta(2)'))
p('DONE')
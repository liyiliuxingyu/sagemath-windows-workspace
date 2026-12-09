import sys
from sage.all import *
from sage.libs.pari import pari
from sage.arith.misc import is_prime, factor
from sage.rings.number_field.number_field import NumberField
from sage.schemes.elliptic_curves.constructor import EllipticCurve
from sage.rings.finite_rings.finite_field_constructor import GF
from sage.rings.polynomial.polynomial_ring_constructor import PolynomialRing
from sage.rings.integer import Integer
def p(*a): print(*a, flush=True)
p('is_prime(2^127-1):', is_prime(2**127-1))
p('factor(20241234):', factor(20241234))
R = PolynomialRing(ZZ, 'x'); x = R.gen()
p('factor ZZ:', factor(x**4-1))
p('NumberField start')
K = NumberField(x**2 - 5, 'a'); p('NumberField:', K, 'disc:', K.discriminant())
p('E start')
E = EllipticCurve([1,2,3,4,5]); p('E disc:', E.discriminant())
p('E card GF(101):', E.change_ring(GF(101)).cardinality())
p('E rank start')
p('E rank:', E.rank())
p('pi:', RR(pi), 'sqrt(-1):', sqrt(-1))
p('pari zeta:', pari('zeta(2)'))
p('DONE')
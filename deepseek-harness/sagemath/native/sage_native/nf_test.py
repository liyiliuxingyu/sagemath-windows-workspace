from sage.all import *
from sage.libs.pari import pari
from sage.rings.number_field.number_field import NumberField
from sage.rings.polynomial.polynomial_ring_constructor import PolynomialRing
def p(*a): print(*a, flush=True)
R = PolynomialRing(QQ, 'x'); x = R.gen()
p('factor QQ (x^2-1):', R(x**2-1).factor())
K = NumberField(PolynomialRing(QQ,'t').gen()**2 - 5, 'a')
p('K disc:', K.discriminant())
p('integral basis:', K.integral_basis())
p('unit group:', K.unit_group())
p('norm(a+1):', (K.gen()+1).norm())
p('DONE')
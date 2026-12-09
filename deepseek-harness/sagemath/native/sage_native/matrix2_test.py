from sage.all import *
from sage.modules.free_module_element import vector
from sage.rings.number_field.number_field import NumberField
from sage.rings.polynomial.polynomial_ring_constructor import PolynomialRing
def p(*a): print(*a, flush=True)
A = matrix(QQ, 3, 3, [1,2,3, 0,1,4, 5,6,0])
p('QQ solve:', A.solve_right(vector(QQ,[1,2,3])))
p('ZZ det:', matrix(ZZ,[[6,1],[2,3]]).det())
K = NumberField(PolynomialRing(QQ,'t').gen()**2-5, 'a')
p('K disc:', K.discriminant(), 'ibasis:', K.integral_basis())
p('K class group:', K.class_group())
p('K units:', K.unit_group())
R = PolynomialRing(QQ, 'x')
p('factor QQ:', R(R.gen()**2-1).factor())
p('factor QQ cubic:', R(R.gen()**3-1).factor())
from sage.arith.misc import is_prime, factor
p('is_prime(2^127-1):', is_prime(2**127-1), 'factor:', factor(20241234))
p('DONE')

import sys
from sage.all import *
from sage.matrix.matrix_integer_dense import Matrix_integer_dense
def p(*a): print(*a, flush=True)
p('import matrix_integer_dense ok')
M = matrix(ZZ, [[1,2],[3,4]])
p('det:', M.det(), 'rank:', M.rank())
M2 = matrix(ZZ, 3, 3, [2,4,6, 1,3,5, 7,8,9])
p('det2:', M2.det(), 'rank2:', M2.rank())
p('hnf:', matrix(ZZ,[[2,4,6],[1,3,5],[7,8,9]]).hermite_form())
A = matrix(ZZ, 3, 3, [2,0,0, 0,3,0, 0,0,5])
B = matrix(ZZ, 3, 2, [6,0, 0,12, 15,0])
p('solve:', A.solve_right(B))
p('charpoly:', matrix(ZZ,[[1,2],[3,4]]).charpoly())
p('minpoly:', matrix(ZZ,[[1,2],[3,4]]).minpoly())
from sage.rings.number_field.number_field import NumberField
from sage.rings.polynomial.polynomial_ring_constructor import PolynomialRing
K = NumberField(PolynomialRing(QQ,'t').gen()**2-5, 'a')
p('K disc:', K.discriminant())
p('integral basis:', K.integral_basis())
p('maximal order:', K.maximal_order())
p('unit group:', K.unit_group())
p('DONE')

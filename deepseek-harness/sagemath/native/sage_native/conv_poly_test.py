from sage.libs.pari import pari
from sage.libs.pari.convert_sage import gen_to_sage
from sage.rings.polynomial.polynomial_ring_constructor import PolynomialRing
from sage.rings.rational_field import QQ
def p(*a): print(*a, flush=True)
g = pari('x - 1')
p('g:', g, 'type:', g.type())
p('list(g):', list(g))
p('gen_to_sage:', gen_to_sage(g))
R = PolynomialRing(QQ, 'x')
p('R(g):', R(g))
g2 = pari('1/2*y - 1/2')
p('g2 list:', list(g2))
p('gen_to_sage g2:', gen_to_sage(g2))
K = PolynomialRing(QQ, 'y')
p('K(g2):', K(g2))
p('DONE')
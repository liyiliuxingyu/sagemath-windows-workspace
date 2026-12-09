from sage.all import *
from sage.schemes.elliptic_curves.constructor import EllipticCurve
from sage.rings.finite_rings.finite_field_constructor import GF
def p(*a): print(*a, flush=True)
E = EllipticCurve([1,2,3,4,5])
p('E:', E)
p('disc:', E.discriminant())
p('conductor:', E.conductor())
p('card GF(101):', E.change_ring(GF(101)).cardinality())
p('E rank:', E.rank())
p('torsion:', E.torsion_subgroup())
p('DONE')

from sage.all import *
def p(*a): print(*a, flush=True)
from sage.schemes.elliptic_curves.constructor import EllipticCurve
p('constructing...')
E = EllipticCurve([1,2,3,4,5])
p('E:', E)
p('disc:', E.discriminant())
p('conductor:', E.conductor())
p('DONE')

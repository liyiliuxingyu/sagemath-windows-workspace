from sage.all import *
def p(*a): print(*a, flush=True)
p('--- farey ---')
from sage.modular.arithgroup.farey_symbol import Farey
F = Farey(5)
p('Farey(5):', F)
p('genus:', F.genus() if hasattr(F,'genus') else 'n/a')
p('--- elliptic ---')
from sage.schemes.elliptic_curves.constructor import EllipticCurve
E = EllipticCurve([1,2,3,4,5])
p('E:', E)
p('disc:', E.discriminant())
p('DONE')

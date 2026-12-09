import sys
from cypari2 import Pari
from sage.all import *
from sage.libs.pari import pari
from sage.arith.misc import is_prime, factor
from sage.rings.number_field.number_field import NumberField
from sage.rings.polynomial.polynomial_ring_constructor import PolynomialRing
def p(*a): print(*a, flush=True)
p('=== PARI 2.17.3 (pure MSVC, GMP kernel) + cypari2 2.2.4 ===')
q = Pari()
p('cypari2 2+2:', q('2+2'))
p('cypari2 2^100:', q('2^100'))
p('cypari2 factor:', q('factor(20241234)'))
p('cypari2 isprime(2^127-1):', q.isprime(q(2**127-1)))
p('cypari2 big int roundtrip:', int(q(2**127-1)) == 2**127-1)
p('cypari2 zeta(2):', q('zeta(2)'))
p('=== Sage integration ===')
p('pari(5):', pari(5))
p('pari(2^127-1) roundtrip ok:', pari(2**127-1) == pari(str(2**127-1)))
p('is_prime(2^61-1):', is_prime(2**61-1))
p('is_prime(2^127-1):', is_prime(2**127-1))
p('factor(20241234):', factor(20241234))
R = PolynomialRing(QQ, 'x')
p('factor QQ (x^2-1):', R(R.gen()**2-1).factor())
K = NumberField(PolynomialRing(QQ,'t').gen()**2-5, 'a')
p('NumberField:', K, 'disc:', K.discriminant())
p('K.gen()+1:', K.gen()+1, 'norm:', (K.gen()+1).norm())
p('pari zeta:', pari('zeta(2)'))
p('DONE')

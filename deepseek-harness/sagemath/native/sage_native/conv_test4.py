from cypari2 import Pari
from cypari2.convert import integer_to_gen
p = Pari()
for v in [0, 1, 5, -7, 2**62, 2**63, 2**127-1]:
    g = p(v)
    print('p(%s) -> %s (equal=%s)' % (v if abs(v) < 10**6 else 'big', g if abs(v) < 10**6 else (str(g)==str(v)), g == p(str(v))))
print('p(5)+p(3) =', p(5) + p(3))
print('isprime(p(2**127-1)):', p.isprime(p(2**127-1)))
print('integer_to_gen(5):', integer_to_gen(5))
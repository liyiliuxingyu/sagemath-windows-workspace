from cypari2 import Pari
p = Pari()
for v in [0, 5, -7, 255, 2**31, 2**62, 2**63, 2**127-1]:
    g = p(v)
    print(v if abs(v)<10**8 else 'big', 'int:', int(g), 'str:', str(g)[:30], 'equal:', int(g)==v, 'hex:', hex(g)[:20])
print('p.isprime(2^127-1):', p.isprime(p(2**127-1)))
print('p(5)+p(3):', p(5)+p(3))
print('zeta:', p('zeta(2)'))
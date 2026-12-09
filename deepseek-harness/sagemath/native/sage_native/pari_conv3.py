from sage.libs.pari import pari
from sage.rings.integer import Integer
n = 2**127-1
print('bits n:', n.bit_length())
for v in [2**63, 2**64, 2**65, 2**100, 2**126, n]:
    N = Integer(v)
    g = pari(N)
    print('v bits', v.bit_length(), 'pari(N) bits:', int(g).bit_length() if int(g)!=0 else 0, 'value ok:', int(g)==v, 'hexdiff:', (v ^ int(g)).bit_length() if int(g)!=v else 0)
print('Integer(pari("2^127-1")) ok:', Integer(pari('2^127-1')) == n)
print('Integer(pari(n)):', Integer(pari(n)))
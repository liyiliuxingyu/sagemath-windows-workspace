from sage.rings.integer import Integer
from sage.libs.pari.convert_sage import new_gen_from_integer
from sage.libs.pari import pari
for e in [64, 65, 100, 127]:
    v = 2**e
    g = new_gen_from_integer(Integer(v))
    print('e', e, 'value:', int(g), 'expected:', v, 'ok:', int(g)==v)
    print('   hex value:', hex(int(g)))
    print('   hex exp  :', hex(v))
    a = pari(v)
    print('   cypari2-path ok:', int(a)==v)
from cypari2 import Pari
from cypari2.convert import integer_to_gen
p = Pari()
print('one:', p.one(), 'zero:', p.zero())
g = integer_to_gen(5)
print('integer_to_gen(5):', g, 'type:', g.type())
print('g.str:', g.str())
print('p(5) again:', p(5))
print('p("5"):', p('5'))
print('p.gen(5):', p.gen(5) if hasattr(p,'gen') else 'n/a')
print('p.PARI_ONE:', p.PARI_ONE)
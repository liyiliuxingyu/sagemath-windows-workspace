from cypari2 import Pari
p = Pari()
for v in [0, 1, 5, -7, 1000003, 2**31-1, 2**31, 2**40, 2**62]:
    try: print('p(%s) = %s' % (v, p(v)))
    except BaseException as e: print('p(%s) FAIL %s' % (v, e))
print('p.stoi(5):', p.stoi(5) if hasattr(p,'stoi') else 'n/a')
print('p(True):', p(True))
print('p(1.5):', p(1.5))
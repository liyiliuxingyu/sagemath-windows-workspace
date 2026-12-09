from cypari2 import Pari
p = Pari()
for v in [5, 255, 2**31, 2**62, 2**63, 2**127-1]:
    g = p(v)
    try: print(v.bit_length() if abs(v)>9 else v, 'int:', int(g), 'hex:', hex(g)[:18], 'oct:', oct(g)[:18], 'equal:', int(g)==v)
    except BaseException as e: print('fail', v, e)
print('p(5).python():', p(5).python(), type(p(5).python()))
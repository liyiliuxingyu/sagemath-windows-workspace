import os
os.add_dll_directory(r'D:\sn\pariport\install\bin')
import cypari2
print('import OK')
from cypari2 import Pari
p = Pari()
print("2+2 =", p('2+2'))
print("2^100 =", p('2^100'))
print("factor =", p('factor(20241234)'))
print("isprime =", p('isprime(2^127-1)'))
print("sqrt2 =", p('sqrt(2)'))
print("zeta2 =", p('zeta(2)'))
print("ellinit =", p('ellinit([1,2,3,4,5]).disc'))
print("quadgen =", p('quadgen(5)'))
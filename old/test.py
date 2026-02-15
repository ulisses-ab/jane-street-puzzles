from math import *

for n in range(1, 18):
    a1 = (1 + sqrt(1+8*n*n)) / (2*n*n)
    a2 = (1 - sqrt(1+8*n*n)) / (2*n*n)

    print(f"n={n}:", "\na1*8=", a1*8, "a2*8=", a2*8)
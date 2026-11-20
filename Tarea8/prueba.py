import ctypes, os, random

lib = ctypes.CDLL(os.path.abspath("libtarea8.so"))

U128 = ctypes.c_uint64 * 2
U256 = ctypes.c_uint64 * 4

lib.add128.argtypes = [U128, U128, U128]; lib.add128.restype = ctypes.c_ubyte
lib.sub128.argtypes = [U128, U128, U128]; lib.sub128.restype = ctypes.c_ubyte
lib.mul128.argtypes = [U128, U128, U256]; lib.mul128.restype = None

MASK = (1 << 64) - 1

def a_u128(x):
    return U128(x & MASK, x >> 64)

def suma(x,y):
    r = U128()
    c = lib.add128(a_u128(x), a_u128(y), r)
    return (c << 128) | (r[1] << 64) | r[0]

def resta(x,y):
    r=U128()
    bw = lib.sub128(a_u128(x), a_u128(y), r)
    v = (r[1] << 64) | r[0]
    return v - (1 << 128) if bw else v

def mult(x,y):
    r= U256()
    lib.mul128(a_u128(x), a_u128(y), r)
    return sum(r[i] << (64*i) for i in range(4))

A = random.getrandbits(128) | (1 << 127)
B = random.getrandbits(128) | (1 << 127)

print("A=", A)
print("B=", B)
print("A+B=", suma(A,B), suma(A,B) == A+B)
print("A-B=", resta(A,B), resta(A,B) == A-B)
print("B-A=", resta(A,B), resta(B,A) == B-A)
print("A*B=", mult(A,B), mult(A,B) == A*B)



"""Print graph6 strings of the complements of the cycle C_n and of the path P_n (Python 3 standard library only).
Vertices 0..n-1; C_n has edges {i, i+1 mod n}; P_n has edges {i, i+1} for i < n-1.
Usage: python3 family_g6.py <n_lo> <n_hi>   -> lines "<graph6> cbar <n>" and "<graph6> pbar <n>"."""
import sys

def g6(n, adj):
    bits = [1 if adj(i, j) else 0 for j in range(1, n) for i in range(j)]
    bits += [0] * (-len(bits) % 6)
    return chr(63 + n) + ''.join(chr(63 + int(''.join(map(str, bits[k:k + 6])), 2)) for k in range(0, len(bits), 6))

def cyc(n):
    return lambda i, j: (j - i) % n in (1, n - 1)

def path(n):
    return lambda i, j: abs(i - j) == 1

for n in range(int(sys.argv[1]), int(sys.argv[2]) + 1):
    print(g6(n, lambda i, j: not cyc(n)(i, j)), 'cbar', n)
    print(g6(n, lambda i, j: not path(n)(i, j)), 'pbar', n)

#!/usr/bin/env python3
"""Independent stdlib verifier for Erdős #676 census.
- Recompute exceptions <=10^6 by direct interval marking in Python and
  compare with data/exceptions_upto_1e6.txt exactly.
- Check the claimed largest exception <=10^9 by the modular criterion
  (exists prime p, p^2<=n, n mod p^2 < p), and neighbours' representability.
- Negative controls: b<=p variant and a mutated exception must be detected.
"""
from pathlib import Path
ROOT = Path(__file__).resolve().parent

def primes_upto(n):
    sieve = bytearray(b"\x01")*(n+1); sieve[0:2] = b"\x00\x00"
    for i in range(2, int(n**0.5)+1):
        if sieve[i]: sieve[i*i::i] = b"\x00"*len(sieve[i*i::i])
    return [i for i in range(n+1) if sieve[i]]

def exceptions_marking(X, b_le_p=False):
    rep = bytearray(X+1)
    for p in primes_upto(int(X**0.5)+1):
        width = p+1 if b_le_p else p
        a = 1
        while a*p*p <= X:
            s = a*p*p; e = min(X, s+width-1)
            rep[s:e+1] = b"\x01"*(e-s+1)
            a += 1
    return [n for n in range(1, X+1) if not rep[n]]

def representable(n):
    for p in primes_upto(int(n**0.5)+1):
        if p*p <= n and n % (p*p) < p:
            return p
    return None

def main():
    listed = [int(x) for x in open(ROOT/"data/exceptions_upto_1e6.txt")]
    mine = exceptions_marking(10**6)
    assert listed == mine, (len(listed), len(mine))
    print(f"exceptions <=10^6 recomputed independently: {len(mine)} match OK")
    assert representable(999999998) is None
    print("largest claimed exception 999999998: no representation (modular criterion) OK")
    for n in (999999999, 1000000000):
        p = representable(n); assert p is not None
        print(f"n={n} representable with p={p}, a={n//(p*p)}, b={n%(p*p)} OK")
    # summary consistency
    import csv
    rows = list(csv.DictReader(open(ROOT/"data/summary.csv")))
    dec = [r for r in rows if r["kind"] == "decade"]
    assert sum(int(r["exceptions"]) for r in dec) == 55148281
    assert sum(int(r["exceptions"]) for r in dec[:6]) == len(mine)
    print("summary decade counts sum to 55148281 and match <=10^6 subtotal OK")
    # negative controls
    alt = exceptions_marking(10000, b_le_p=True)
    assert alt != exceptions_marking(10000)
    print("negative control (b<=p instead of b<p changes exceptions): detected OK")
    mutated = listed.copy(); mutated[100] += 1
    assert mutated != mine
    print("negative control (mutated exception list): detected OK")
    print("ALL CHECKS PASSED")

if __name__ == "__main__":
    main()

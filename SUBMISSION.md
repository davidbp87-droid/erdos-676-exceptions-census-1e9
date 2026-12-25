# Submission — Erdős #676 — exceptions to n=a p^2+b up to 10^9

Repository: https://github.com/davidbp87-droid/erdos-676-exceptions-census-1e9

## Problem and status
Is every sufficiently large integer of the form a p^2+b with p prime,
a>=1, 0<=b<p? No: infinitely many exceptions have been proved
(Howe et al.; review 225jdt; update 2026-12-25). Almost all integers
have the form and exceptions up to x are O(x/(log x)^c).
OEIS: A390181 (exceptional integers).

## Result
Exact census of exceptions n<=1,000,000,000 by segmented interval marking:
- 55,148,281 exceptions <=10^9; largest exception 999,999,998.
- Exceptions by decade: [10^6,10^7): 629,639 (density 0.06996);
  [10^7,10^8): 5,485,400 (0.06095); [10^8,10^9): 48,949,430 (0.05439).
- Full exception list up to 10^6 (83,812 values) in
  data/exceptions_upto_1e6.txt; FNV-1a-64 hash of the full exception list
  (uint64 little-endian) = 7eff871527aba3e0. Summary in data/summary.csv.

## Method and verification
Segmented marking of intervals [a p^2, a p^2+p-1] for primes p<=sqrt(X),
a>=1, in blocks of 10^7. Exact integer arithmetic.
Independent verification: verify.py (Python standard library only) —
see ADVERSARIAL.md for the checks and negative controls. Reproduction:
```
gcc -O2 -std=c11 -o main main.c -lm && nice -n 10 ./main 1000000000 data/summary.csv data/exceptions_upto_1e6.txt && python3 verify.py
```

## Caveats
OEIS A390181 was identified but its b-file extent was not returned by the
search index used; the claim is the census to 10^9, not a specific b-file
extension. (Exceptions are in fact infinite, by Howe et al. above;
this finite census neither proves nor is needed for that.)

## Authorship and disclosures

- Author: David Balsa <davidbp87@gmail.com>
- Consent to publish: yes.
- AI disclosure: this work was produced with Muse (Meta) Spark 1.3.
  David Balsa authorised the work but did not personally check the mathematics.
- Peer review: none. This is a partial finite result; it does not solve the
  problem and is not claimed to be prize-eligible.

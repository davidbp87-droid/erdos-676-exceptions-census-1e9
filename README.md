# Erdős #676 — exceptions to n=a p^2+b up to 10^9

**Update (2026-12-25):** infinitely many exceptions have now been
proved (Howe et al.; review 225jdt), so the answer to the eventual-
coverage question is negative. The census below is finite data
consistent with that, not evidence about infinitude.

## Problem and status
Is every sufficiently large integer of the form a p^2+b with p prime,
a>=1, 0<=b<p? No: infinitely many exceptions have been proved
(Howe et al.; review 225jdt; update 2026-12-25). Almost all integers
have the form and exceptions up to x are O(x/(log x)^c).
OEIS: A390181 (exceptional integers).

## Finite result obtained here
Exact census of exceptions n<=1,000,000,000 by segmented interval marking:
- 55,148,281 exceptions <=10^9; largest exception 999,999,998.
- Exceptions by decade: [10^6,10^7): 629,639 (density 0.06996);
  [10^7,10^8): 5,485,400 (0.06095); [10^8,10^9): 48,949,430 (0.05439).
- Full exception list up to 10^6 (83,812 values) in
  data/exceptions_upto_1e6.txt; FNV-1a-64 hash of the full exception list
  (uint64 little-endian) = 7eff871527aba3e0. Summary in data/summary.csv.

## Method
Segmented marking of intervals [a p^2, a p^2+p-1] for primes p<=sqrt(X),
a>=1, in blocks of 10^7. Exact integer arithmetic.

## Caveats
OEIS A390181 was identified but its b-file extent was not returned by the
search index used; the claim is the census to 10^9, not a specific b-file
extension. (Exceptions are in fact infinite, by Howe et al. above;
this finite census neither proves nor is needed for that.)
This is a partial finite advance only: the problem remains open, no complete
solution and no prize eligibility is claimed.

## Files
main.c, verify.py, data/summary.csv, data/exceptions_upto_1e6.txt, logs/run.log, logs/verify.log, README.md, ADVERSARIAL.md, SUBMISSION.md, SHA256SUMS.

## Reproduction
```
gcc -O2 -std=c11 -o main main.c -lm && nice -n 10 ./main 1000000000 data/summary.csv data/exceptions_upto_1e6.txt && python3 verify.py
```
CPU was run with `nice -n 10`. verify.py uses only the Python standard library.

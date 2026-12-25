# Adversarial review — Erdős #676

- a>=1 enforced (intervals start at p^2); b<p strict (width p, not p+1).
- Independent Python marking reproduces all 83,812 exceptions <=10^6.
- Largest exception 999,999,998 checked by the modular criterion
  (no prime p with p^2<=n and n mod p^2<p); neighbours shown representable.
- Block-boundary intervals clipped on both sides; decade/dyadic counts
  sum to the total.
- Negative controls: b<=p variant changes the exception set; mutated
  exception list detected.

Clean-copy test: the package was copied to a fresh directory, hashes checked
against SHA256SUMS, and verify.py rerun there (see batch record).

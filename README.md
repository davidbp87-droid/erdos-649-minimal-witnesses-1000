# Erdős #649 — exact minimal witnesses for (P(n), P(n+1)) = (p, q), primes p, q ≤ 1000

Problem #649 (erdosproblems.com/649): let P(m) be the greatest prime factor
of m. Is it true that for any two primes p, q there is n with P(n) = p and
P(n+1) = q? The answer as stated is no (e.g. p = 2, q = 7; Alan Tong's
quadratic-residue argument gives, for each p, infinitely many such q).
Tong's follow-up — for a given odd q, are there infinitely many p with no
such n? — is open. This package is a finite partial result only: it does
not solve #649 or Tong's question, and there is no prize.

## Result (exact census, 2026-12-30)

For the 168 primes p, q ≤ 1000 (28224 ordered pairs), an exact census of
every 2 ≤ n ≤ 10^10 gives:

- **27448 pairs realised**, each with its **exact minimal witness n**
  (first occurrence in the census) in `table.tsv`. Largest minimal
  witness: (p, q) = (313, 3) at n = 6879707135.
- **168 diagonal pairs (p, p) impossible** (a prime cannot divide both
  n and n+1).
- **81 pairs impossible by the Tong-type quadratic-residue criterion**:
  q ≡ 3 (mod 4) and every prime r ≤ p, r ≠ q, is a quadratic residue
  mod q. Then every prime factor of n is ≤ p and ≠ q (since q | n+1),
  so n is a residue mod q, but n ≡ −1 (mod q) and −1 is a non-residue.
  The 81 pairs are recomputed by `verify.py`; e.g. (2, 7), (2, 23),
  (3, 23), (5, 71), (7, 311), (11, 479).
- **527 pairs unresolved here**: no witness with n ≤ 10^10 and not ruled
  out by the criterion above. Their minimal witness, if any, exceeds
  10^10, or another obstruction applies. No claim is made for them.

27448 + 168 + 81 + 527 = 28224. In the census range there are
8389983 values of n with both P(n), P(n+1) ≤ 1000 (shard logs).

## Method

`census649.c`: segmented exact division. For each segment it divides out
every prime ≤ 10^5 = sqrt(10^10); a remainder > 1 is then prime and is
the greatest prime factor. Four shards [2, 2.5·10^9), …, [7.5·10^9,
10^10] (nice -n 10); shard logs included. First occurrences per pair are
merged into `table.tsv` (SHA-256
ab1bfbba321245790cb00de8755fd925652bcd67fea3f74e7b64602b639f955b).

## Verification (adversarial)

- Control against OEIS A006530 (entry, Links and b-file read 2026-12-30;
  b-file has 100000 terms): first occurrences for n < 100000 match the
  b-file exactly (16446 pairs). This control caught and fixed a bug
  (prime table truncated at sqrt(hi) for small hi) before the full run.
- `verify.py` (stdlib only): factors every witness n and n+1 by trial
  division; recomputes the 27448/168/81/527 classification; checks the
  QR criterion never fires on a realised pair; brute-force sieve minima
  for n < 200000 match the table; negative controls.
- `second_check.py`: independent Python implementation (sieve marking,
  no shared code) on [10^9, 1.02·10^9): first-occurrence list
  byte-identical to the C program on that range (16253 pairs).
- Minimality/absences beyond the checked subranges rest on the C census
  itself; `verify.py` does not rerun all 10^10 values.

Run: `./run_tests.sh` (compiles the C census, reruns a small range,
runs `verify.py`).

## Novelty

See `NOVELTY.md`. Checked 2026-12-30 before computing and refreshed
before publishing: OEIS A006530 entry/Links/b-file, EPAD board
(#649 DISPROVED, no census submission found), teorth status, web search
for Zenodo/DataCite/GitHub records of such a table. Gaps: Zenodo API
returned 429 and DataCite API did not answer, so those were searched
only via the web; forum not read in full; code search not exhaustive.
A negative search is not a priority claim.

## Signature / disclosure

Signed: David Balsa <davidbp87@gmail.com>. Consent: yes. Prepared with
Muse (Meta) Spark 1.3. David authorised this work and did not personally
check the computation. No peer review.

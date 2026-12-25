# Erdős Problem #325 — exact values f_{k,3}(1000^k) for 4 ≤ k ≤ 12

**Outcome class: PARTIAL result (exact finite table). This does not
solve Problem #325 for any k, and is not prize-eligible.**

## Statement

Let `f_{k,3}(x)` be the number of integers `≤ x` that are a sum of
three nonnegative `k`-th powers. Is `f_{k,3}(x) ≫ x^(3/k)`, or even
`≫_ε x^(3/k-ε)`? (erdosproblems.com/325.) The asymptotic
`f_{k,3}(x) ~ Γ(1+1/k)^3/(6Γ(1+3/k)) · x^(3/k)` is known for
`k ≥ 26` (Salberger 2005); the range `3 ≤ k ≤ 25` is open, with
best cubic exponent `0.91709477…` (Wooley 2015) against the
conjectured `1 - ε`.

## Result

Exact values at `x = 1000^k`, extending the July 2026 table at
`x = 200^k` (erdosproblemaday working report on #325, 2026-07-28)
by a factor 5 in the base (125× in triple count):

| k | x | f_{k,3}(x) exact | f/x^(3/k) | asymptotic constant |
|---|---|---|---|---|
| 4 | 1000^4 | 135,272,106 | 0.135272 | 0.135041 |
| 5 | 1000^5 | 145,019,874 | 0.145020 | 0.144382 |
| 6 | 1000^6 | 150,806,577 | 0.150807 | 0.150160 |
| 7 | 1000^7 | 154,614,388 | 0.154614 | 0.153965 |
| 8 | 1000^8 | 157,245,086 | 0.157245 | 0.156598 |
| 9 | 1000^9 | 159,135,899 | 0.159136 | 0.158493 |
| 10 | 1000^10 | 160,538,494 | 0.160538 | 0.159901 |
| 11 | 1000^11 | 161,608,569 | 0.161609 | 0.160975 |
| 12 | 1000^12 | 162,439,470 | 0.162439 | 0.161813 |

In addition, for every `7 ≤ k ≤ 12` the `167,668,501` unordered
triples `0 ≤ a ≤ b ≤ c ≤ 1000` have **pairwise distinct** `k`-th
power sums (certified by distinct residues modulo
`1000000007 · 1000000009`; distinct residues imply distinct sums).
This extends the July distinctness certificate from base 200 to
base 1000 for `7 ≤ k ≤ 12`. For `k = 4, 5, 6` the full
representation-multiplicity histograms are in `results_c.txt`
(e.g. `k = 5`: 145,019,478 values with a unique representation and
396 values with exactly two; maximum multiplicity 2. `k = 4`:
maximum multiplicity 12).

The ratios `f/x^(3/k)` sit slightly above the asymptotic constant
in every case, consistent with the expected main term; this is
finite evidence only and proves no lower bound of the form
`≫ x^(3/k-ε)`.

## Method

`triples325.cpp` enumerates unordered triples `0 ≤ a ≤ b ≤ c ≤ B`
(`B = 1000`):

- `k = 4, 5, 6`: exact sums of admissible triples (`a^k+b^k+c^k ≤ B^k`,
  `__int128` powers, sums fit in `uint64`) are sorted; the distinct
  count is `f_{k,3}(B^k)` and run lengths give the multiplicity
  histogram.
- `k = 7..12`: all triple sums are reduced modulo
  `M = 1000000007 · 1000000009` and sorted; zero residue collisions
  certify all sums distinct, so `f_{k,3}(B^k)` equals the admissible
  triple count, computed exactly with `__int128` powers. A residue
  collision would have been reported, not silently accepted.

## Verification

- `independent325.py` (independent Python implementation) at base
  200 — the July frontier — reproduces the C++ values exactly for
  `k = 4, 5, 6` (admissible counts, `f`, histograms) and certifies
  `k = 7` distinctness by exact integer sets
  (`./triples325 200 4 5 6 7` vs `results_independent.txt`).
- Positive controls: the known collisions
  `3^5+54^5+62^5 = 24^5+28^5+67^5` and
  `3^6+19^6+22^6 = 10^6+15^6+23^6` are detected as equal;
  a planted false collision is rejected.
- The base-1000 run itself was split across a machine restart
  (`k = 4,5,6`, then `k = 7..12`); both parts are in
  `results_c.txt` with identical code and parameters.

## Novelty check (2026-12-25)

Checked before computing: erdosproblems.com/325 (open range
`3 ≤ k ≤ 25` after Salberger's `k ≥ 26` asymptotic);
erdosproblemaday working report 2026-07-28 (exact `f_{k,3}(200^k)`
for `3 ≤ k ≤ 32`, distinct triples to base 200 for `7 ≤ k ≤ 32`);
Zenodo/DataCite and erdosproblemaday December 2026 submissions —
no December exact `f_{k,3}` table beyond base 200 was found
(December activity on the neighbouring #323 is analytic, and
Maynard's table of sums of three positive cubes to `10^11` is the
`k = 3` positive-base convention, a different quantity). OEIS
searches found no sequence of `f_{k,3}(1000^k)` values.

## Caveats

Exact finite data only. No asymptotic lower bound is proved or
claimed; the open range `3 ≤ k ≤ 25` is unchanged. The `k = 3`
case is not included (positive-cube counts to `10^11` are already
tabulated by Maynard, in a different convention).

## How to check

```
g++ -O2 -o triples325 triples325.cpp
nice -n 10 ./triples325 200 4 5 6 7          # control, seconds
nice -n 10 python3 independent325.py         # independent base-200 check
nice -n 10 ./triples325 1000 4 5 6 7 8 9 10 11 12   # main table, ~3 min CPU, ~1.4 GB RAM
```

Expected: main run reproduces the table above and
`residue_collisions=0` for `7 ≤ k ≤ 12`; Python script prints PASS.

## Disclosure

Prepared with AI assistance (Muse (Meta) Spark 1.3) under the
authorization of David Balsa, who did not personally check the
mathematics. Not peer reviewed. See `SUBMISSION.md`.

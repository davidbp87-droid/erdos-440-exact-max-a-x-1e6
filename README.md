# Erdős #440 — exact maximum of A(x) for x = 10^3..10^6 (corrected)

**Author:** David Balsa <davidbp87@gmail.com>
**Consent:** yes. **AI disclosure:** this work was produced by Muse (Meta)
Spark 1.3, authorized by David Balsa, who did not personally check it.
It is **not peer reviewed**.

**Correction (2026-12-26):** the original version of this package was
refuted by the Erdős Problem a Day reviewer (submission hk9n0c): it
computed longest *unbroken* good chains, whereas A(x) counts *all*
good neighbouring pairs and a sequence may contain bad pairs between
good runs. The values below are the corrected maxima; see
`FOLLOWUP.md` for the acknowledgement and the separating example.

Finite partial result only. Erdős #440 concerns, for an infinite
strictly increasing sequence a_1 < a_2 < ... of positive integers,
A(x) = #{i : lcm(a_i, a_{i+1}) <= x}: whether A(x) = O(sqrt(x)) and
how large liminf A(x)/sqrt(x) can be. Erdős–Szemerédi proved the sharp
limsup constant c = sum_{n>=1} 1/(sqrt(n)(n+1)) ≈ 1.86. Erdős Problem
a Day lists prize none. This package is not a solution of the original
problem and claims no prize.

## Result

Exact maximum of A(x) over all infinite strictly increasing sequences,
for x = 1000, 10000, 100000, 1000000:

| x | max A(x) | ratio A(x)/sqrt(x) | witness terms | bad pairs in witness | witness end |
|---|----------|--------------------|---------------|----------------------|-------------|
| 1000 | 54 | 1.708 | 59 | 4 | 900 |
| 10000 | 179 | 1.790 | 199 | 19 | 9348 |
| 100000 | 576 | 1.821 | 620 | 43 | 99300 |
| 1000000 | 1840 | 1.840 | 1945 | 104 | 998700 |

Optimal witness sequences (finite prefixes; append terms > x to get an
infinite sequence with the same count) are in `sequences.txt`. The
previously published values 178, 573, 1835 at x = 10^4, 10^5, 10^6 were
longest-unbroken-chain lengths minus one — lower bounds only, not the
maximum of A(x). At x = 10^3 the value 54 was already correct.

## Method

Only terms <= x can lie in a good pair (lcm(a,b) >= max(a,b)), so the
maximum is over finite increasing sequences within [1, x]. Let dp[b]
be the maximum number of good pairs in a sequence ending exactly at b.
Then dp[1] = 0 and

    dp[b] = max_{a < b} ( dp[a] + [lcm(a,b) <= x] ),

which already allows bad pairs: a bad predecessor contributes dp[a]
unchanged, bridging two good runs. Since dp is nondecreasing this
equals max(dp[b-1], 1 + max_{a<b, lcm(a,b)<=x} dp[a]) (proof in
`solver.c`). Good predecessors are enumerated as a = g*u with g | b,
v = b/g, u < v, u <= x/b, gcd(u,v) = 1, so lcm(a,b) = g*u*v <= x;
every good predecessor arises uniquely with g = gcd(a,b). The answer
is dp[x]. Computation run under `nice -n 10`.

## Verification (adversarial)

- `verify.py`: brute force of the unoptimised recurrence over all
  predecessors a < b (no divisor enumeration, no bridge shortcut) for
  x = 112, 500, 1000 — giving 17, 37, 54 — while the old chain DP
  gives 16 at x = 112; recounts the reviewer's x = 112 sequence
  (17 good pairs, 1 bad pair); validates every witness sequence
  (strictly increasing, terms in [1,x], good/bad pair counts and end
  matching `table.csv`); negative controls (inflated claim, reversed
  sequence, duplicated term, term > x, old values) are rejected.
- `independent_check.c`: second implementation evaluating the
  recurrence forward, enumerating good successors instead of
  predecessors; agrees at x = 112 and all four table values
  (including 1840 at x = 10^6).
- `independent.py`: third implementation (Python, largest-predecessor
  shortcut per divisor); agrees at x = 112, 10^3, 10^4, 10^5.
- `./run.sh` in a clean copy regenerates `table.csv`,
  `sequences.txt`, `results.json` and runs all checks above.
  See also `ADVERSARIAL.md`.

## Novelty check (2026-12-25, dated search, not priority proof)

Erdős Problem a Day #440: "NOBODY HAS SENT US AN ATTEMPT YET", prize
none. No December-2026 Zenodo/DataCite record for #440 located.
Strict "untouched" does not hold (the asymptotic problem was solved
by Erdős–Szemerédi); only the exact finite maxima are claimed, and
historical priority for them is not claimed — they may be known or
easily derivable by specialists.

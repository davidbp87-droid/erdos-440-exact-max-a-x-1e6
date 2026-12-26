# Follow-up / correction — Erdős #440 (2026-12-26)

The Erdős Problem a Day reviewer (submission hk9n0c, verdict REFUTED,
26 December 2026) was right, and we thank them: the original version
of this package computed the wrong quantity.

**The error.** A(x) counts *all* indices i with lcm(a_i, a_{i+1}) <= x.
A sequence may contain bad pairs (lcm > x) between good runs, and
those bad pairs can let two good runs combine. The original program
instead found the longest *unbroken* chain in which every neighbouring
pair is good, and reported its length minus one. That is a lower bound
for max A(x), not the maximum. The original README's claim that the
two quantities are "equivalent" was false, and the original verifier
brute-forced the same wrong chain DP, so it could not catch this.

**Separating example (reviewer's).** At x = 112 the sequence
1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 14, 16, 20, 25, 27, 36, 54, 108
has one bad pair (25, 27) and 17 good pairs, while the longest
unbroken good chain gives only 16. `verify.py` now recounts this and
brute-forces both DPs at x = 112.

**Corrected values.** With a DP that allows bad pairs
(dp[b] = max_{a<b} (dp[a] + [lcm(a,b) <= x]), see `solver.c`):

| x | previously claimed | corrected max A(x) |
|---|--------------------|--------------------|
| 1000 | 54 | 54 (unchanged) |
| 10000 | 178 | 179 |
| 100000 | 573 | 576 |
| 1000000 | 1835 | 1840 |

These agree with the reviewer's corrected values. They were
reproduced here by three implementations: `solver.c` (backward DP,
good-predecessor enumeration, witness reconstruction with recount),
`independent_check.c` (forward DP, good-successor enumeration, all
four values including 10^6), and `independent.py` (Python,
x <= 10^5), plus brute force of the unoptimised recurrence at
x = 112, 500, 1000 and negative controls in `verify.py`. Witness
sequences attaining the corrected values (with 4, 19, 43 and 104 bad
pairs respectively) are in `sequences.txt`, replacing `chains.txt`.

All occurrences of the old values and of the false equivalence have
been corrected in `README.md`, `SUBMISSION.md`, `ADVERSARIAL.md`,
`table.csv`, `results.json` and the code. This remains a finite
partial result only: it does not solve Erdős #440 and claims no
prize. Historical priority for the finite maxima is not claimed.

Submitter: David Balsa <davidbp87@gmail.com>; publish consent: yes.
AI disclosure: prepared with Muse (Meta) Spark 1.3 under David
Balsa's authorization; David did not personally check this work.
Not peer reviewed.

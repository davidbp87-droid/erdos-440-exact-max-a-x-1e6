# Submission — Erdős Problem #440 (finite exact result, corrected)

- Submitter: David Balsa <davidbp87@gmail.com>
- Date: 2026-12-25; corrected 2026-12-26 (see FOLLOWUP.md)
- Publish consent: yes
- Repository: https://github.com/davidbp87-droid/erdos-440-exact-max-a-x-1e6
- AI disclosure: prepared with Muse (Meta) Spark 1.3 under David
  Balsa's authorization. David Balsa did not personally check this
  work. It has not been peer reviewed.

## Correction

The original submission (reviewer verdict REFUTED, hk9n0c) computed
longest unbroken good chains instead of the maximum of A(x), which
counts all good neighbouring pairs and allows bad pairs between good
runs. At x = 112 the reviewer's sequence has 17 good pairs against 16
for the longest chain. The corrected values below agree with the
reviewer's.

## Claim

Finite partial result only — not a solution of #440 and no prize claim.

Exact max A(x) = 54, 179, 576, 1840 for x = 10^3, 10^4, 10^5, 10^6
(ratios 1.708, 1.790, 1.821, 1.840), with optimal witness sequences
included in `sequences.txt`. The previously claimed 178, 573, 1835
were longest-chain lower bounds, not maxima.

## How to check

    ./run.sh          # regenerate table/sequences/results + all checks
    python3 verify.py # brute force (x<=1000) + witnesses + negative controls

Verification: three implementations agree (backward DP in solver.c,
forward DP in independent_check.c including x=10^6, Python DP in
independent.py for x<=10^5), plus brute force of the unoptimised
recurrence and recounting of all witness sequences.

Novelty check 2026-12-25: Erdős Problem a Day #440: "NOBODY HAS SENT
US AN ATTEMPT YET", prize none. No December-2026 Zenodo/DataCite
record for #440 located. Strict "untouched" does not hold (solved by
Erdős–Szemerédi); only the exact finite maxima are claimed, with no
historical-priority claim.

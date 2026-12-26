# Erdős #440 — exact maximum of A(x) for x=10^3..10^6

Finite partial result only. Erdős #440 asks whether A(x), the number of indices i with lcm(a_i,a_{i+1})<=x for an infinite increasing sequence A, is O(sqrt(x)) and how large liminf A(x)/sqrt(x) can be; Erdős–Szemerédi proved the sharp limsup constant c=sum 1/(sqrt(n)(n+1)) approx 1.86. Erdős Problem a Day lists prize none. This package is not a solution
of the original problem and claims no prize.

## Result

Exact maximum of A(x) over all increasing sequences (equivalently longest chain a_1<...<a_L with consecutive lcm<=x, maximum A(x)=L-1; any finite chain extends to an infinite sequence) computed for x=1000,10000,100000,1000000: max A(x)=54, 178, 573, 1835, ratios A(x)/sqrt(x)=1.708, 1.780, 1.812, 1.835, approaching the Erdős–Szemerédi constant approx 1.86 from below. Extremal chains are in `chains.txt` (ending 960, 9240, 90720, 997920).

## Method

`solver.c` dynamic programming over b=1..x: predecessors a<b with lcm(a,b)<=x are enumerated as a=g*u where g|b, v=b/g, u<=min(x/b,v-1), gcd(u,v)=1 (then lcm(a,b)=g*u*v<=x); dp[b]=1+max dp[a]. Computation run under `nice -n 10`.

## Verification (adversarial)

`verify.py` brute-force pair DP for x<=2000 (including x=1000), validates every extremal chain (strictly increasing, consecutive lcm<=x, length matches table); tamper control rejected. See `ADVERSARIAL.md`. Clean-copy `./run.sh` regenerates
the table, summary and verifier output.

## Novelty check (2026-12-25, dated search, not priority proof)

Erdős Problem a Day #440: "NOBODY HAS SENT US AN ATTEMPT YET", prize none. No December-2026 Zenodo/DataCite record for #440 located. Strict "untouched" does not hold (solved by Erdős–Szemerédi); only the exact finite maxima are claimed.

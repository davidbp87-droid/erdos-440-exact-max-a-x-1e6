# Adversarial self-audit — #440 (rewritten 2026-12-26 after REFUTED verdict)

The original audit missed the actual error: it checked the chain DP
against itself. The definition, not the enumeration, was wrong.

- Definition: A(x) counts ALL good neighbouring pairs; bad pairs may
  sit between good runs. Longest unbroken good chain is a different,
  smaller quantity (x=112: 16 vs 17; see FOLLOWUP.md). Any future
  check must start from the unoptimised recurrence
  dp[b] = max_{a<b} (dp[a] + [lcm(a,b) <= x]), which verify.py now
  brute-forces directly at x=112, 500, 1000.
- Bridge shortcut: solver.c replaces max over bad predecessors by
  dp[b-1]. Justified only because dp is nondecreasing and, if every
  a attaining dp[b-1] were good against b, the good term would give
  dp[b-1]+1. The brute force above tests the shortcut at small x;
  independent_check.c (forward, successors) and independent.py
  (largest predecessor per divisor) test it at larger x.
- Predecessor enumeration completeness: a<b, lcm(a,b)<=x iff writing
  g=gcd(a,b), a=g*u, b=g*v, coprime u<v and g*u*v<=x, i.e. u<=x/b.
  Successor enumeration in independent_check.c is the mirror image;
  agreement of the two directions checks both.
- Witness reconstruction: bridge parents jump to the earliest index
  attaining dp[b]; solver.c asserts that edge is really bad and
  recounts good pairs in the printed sequence. verify.py recounts
  independently from sequences.txt.
- Finite vs infinite: terms > x lie in no good pair; restricting an
  infinite sequence to terms <= x keeps its count, and any finite
  sequence extends by terms > x without adding good pairs.
- Off-by-one: A(x) counts pairs, not terms; witnesses have
  terms = good + bad + 1, checked in verify.py.
- Negative controls: inflated max_A, reversed sequence, duplicated
  term, term > x, and the old values 178/573/1835 are rejected.
- Remaining risk: all implementations share the DP formulation; the
  formulation itself is only brute-force-tested at x<=1000. The
  proof of the recurrence is in solver.c/README for human checking.

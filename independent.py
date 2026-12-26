#!/usr/bin/env python3
"""Third implementation for Erdős #440, in Python, for x <= 10^5.

Uses the recurrence dp[b] = max(dp[b-1], 1 + max_{a<b, lcm(a,b)<=x} dp[a])
(see solver.c), but with a different inner step: dp is nondecreasing,
so for each divisor g of b only the LARGEST good predecessor of the
form a = g*u (u <= x/b, u < b/g, gcd(u, b/g) = 1) can maximise dp[a].
Checks its values against table.csv for x = 112, 10^3, 10^4, 10^5.
"""
import csv
import math


def solve(X):
    divs = [[] for _ in range(X + 1)]
    for g in range(1, X + 1):
        for b in range(g, X + 1, g):
            divs[b].append(g)
    dp = [0] * (X + 1)
    for b in range(2, X + 1):
        best = dp[b - 1]
        T = X // b
        for g in divs[b]:
            v = b // g
            umax = T if T < v - 1 else v - 1
            for u in range(umax, 0, -1):
                if math.gcd(u, v) == 1:
                    cand = dp[g * u] + 1
                    if cand > best:
                        best = cand
                    break
        dp[b] = best
    return dp[X]


def main():
    rows = {int(r["x"]): int(r["max_A"]) for r in csv.DictReader(open("table.csv"))}
    for X, expected in [(112, 17)] + [(x, rows[x]) for x in (1000, 10000, 100000)]:
        got = solve(X)
        print(f"independent.py: max A({X}) = {got} (expected {expected})")
        assert got == expected, X
    print("independent.py OK")


if __name__ == "__main__":
    main()

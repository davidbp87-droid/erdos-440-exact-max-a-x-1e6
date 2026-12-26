#!/usr/bin/env python3
"""Verifier for Erdős #440 corrected package.

1. Brute force of the UNOPTIMISED recurrence
       dp[b] = max_{a<b} (dp[a] + [lcm(a,b) <= x]),  dp[1] = 0,
   answer dp[x], for x = 112, 500, 1000, checking every predecessor
   a < b directly (no divisor enumeration, no bridge shortcut).
   Also brute-forces the old unbroken-chain DP to confirm it gives
   the previously published (wrong-for-A(x)) values 16 at x=112.
2. The reviewer's example sequence at x=112 recounts to 17 good
   pairs with exactly one bad pair.
3. Every witness sequence in sequences.txt is strictly increasing,
   within [1, x], and recounts to exactly the table's max_A good
   pairs and bad_pairs bad pairs, ending at the table's end.
4. Negative controls: inflated claim, reversed sequence, duplicated
   term, term > x, and the old table values are all rejected.
"""
import csv
import math

OLD_WRONG = {10000: 178, 100000: 573, 1000000: 1835}  # longest-chain values
REVIEWER_SEQ_112 = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 12, 14, 16, 20, 25, 27, 36, 54, 108]


def good(a, b, x):
    return a * b // math.gcd(a, b) <= x


def brute_max_A(X):
    """Unoptimised DP over all predecessors; bad pairs allowed."""
    dp = [0] * (X + 1)
    for b in range(2, X + 1):
        dp[b] = max(dp[a] + (1 if good(a, b, X) else 0) for a in range(1, b))
    return dp[X]


def brute_chain(X):
    """Old (wrong for A(x)) DP: longest unbroken good chain, minus 1."""
    dp = [1] * (X + 1)
    for b in range(1, X + 1):
        for a in range(1, b):
            if good(a, b, X):
                dp[b] = max(dp[b], dp[a] + 1)
    return max(dp) - 1


def count_pairs(seq, x):
    g = sum(1 for a, b in zip(seq, seq[1:]) if good(a, b, x))
    return g, len(seq) - 1 - g


def sequence_ok(seq, x, claimed_good):
    if any(not (1 <= t <= x) for t in seq):
        return False
    if any(a >= b for a, b in zip(seq, seq[1:])):
        return False
    return count_pairs(seq, x)[0] == claimed_good


def main():
    rows = {int(r["x"]): r for r in csv.DictReader(open("table.csv"))}
    table = {x: int(r["max_A"]) for x, r in rows.items()}

    # 1. brute force
    assert brute_max_A(112) == 17
    assert brute_chain(112) == 16  # the old method undercounts already here
    for X in (500, 1000):
        got = brute_max_A(X)
        print(f"brute unoptimised DP: max A({X}) = {got}")
        if X in table:
            assert got == table[X], X
    print("brute unoptimised DP: max A(112) = 17, old chain DP = 16")

    # 2. reviewer's example
    assert count_pairs(REVIEWER_SEQ_112, 112) == (17, 1)

    # 3. witnesses
    seen = set()
    for line in open("sequences.txt"):
        parts = line.split()
        X = int(parts[0][2:])
        seq = list(map(int, parts[1:]))
        seen.add(X)
        g, bad = count_pairs(seq, X)
        assert sequence_ok(seq, X, table[X]), X
        assert bad == int(rows[X]["bad_pairs"]), X
        assert len(seq) == int(rows[X]["terms"]), X
        assert seq[-1] == int(rows[X]["end"]), X
        ratio = table[X] / math.sqrt(X)
        assert abs(ratio - float(rows[X]["ratio"])) < 1e-6, X
        print(f"x={X}: witness {len(seq)} terms, {g} good pairs, {bad} bad pairs, end {seq[-1]}")
    assert seen == set(table), seen

    # 4. negative controls
    X = 1000000
    seq = [int(t) for t in open("sequences.txt").readlines()[-1].split()[1:]]
    assert not sequence_ok(seq, X, table[X] + 1), "inflated claim accepted"
    assert not sequence_ok(seq[::-1], X, table[X]), "reversed sequence accepted"
    assert not sequence_ok(seq[:5] + [seq[4]] + seq[5:], X, table[X]), "duplicate accepted"
    assert not sequence_ok(seq + [X + 1], X, table[X]), "term > x accepted"
    for x, old in OLD_WRONG.items():
        assert table[x] != old and table[x] > old, x
    print("negative controls rejected: inflated claim, reversed, duplicate, term>x, old values")
    print("verify440 OK")


if __name__ == "__main__":
    main()

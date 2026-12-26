/* Independent second implementation for Erdős #440 (see solver.c for
 * the definition and the DP).  This program evaluates the same
 * recurrence in the forward direction, enumerating good SUCCESSORS
 * instead of good predecessors:
 *
 *   dp[b] (maximum good pairs in a sequence ending exactly at b) is
 *   finalised when b is reached in increasing order: every good
 *   predecessor a < b has already relaxed dp[b] with dp[a] + 1, and
 *   the bridge term dp[b-1] is already final.
 *   Successors c > b with lcm(b,c) <= x are enumerated as c = g*v
 *   where g | b, u = b/g, v > u, v <= x/b, gcd(u,v) = 1
 *   (then gcd(b,c) = g and lcm(b,c) = g*u*v <= x; every good
 *   successor arises uniquely this way).
 *
 * It reads table.csv and checks every row against its own values.
 * Written separately from solver.c; agreement is a check on the
 * enumeration and on the bridge term, not on the DP formulation
 * itself (verify.py brute-forces the unoptimised recurrence).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

static int solve_forward(int X) {
    int *dp = calloc(X + 1, sizeof(int));
    /* divisor lists */
    int *dcnt = calloc(X + 2, sizeof(int));
    for (int g = 1; g <= X; g++)
        for (int b = g; b <= X; b += g) dcnt[b]++;
    int *off = malloc((X + 2) * sizeof(int));
    off[1] = 0;
    for (int b = 1; b <= X; b++) off[b + 1] = off[b] + dcnt[b];
    int *divs = malloc(off[X + 1] * sizeof(int));
    int *cur = malloc((X + 2) * sizeof(int));
    for (int b = 1; b <= X; b++) cur[b] = off[b];
    for (int g = 1; g <= X; g++)
        for (int b = g; b <= X; b += g) divs[cur[b]++] = g;

    for (int b = 1; b <= X; b++) {
        if (b > 1 && dp[b - 1] > dp[b]) dp[b] = dp[b - 1]; /* bridge */
        int T = X / b;
        for (int di = off[b]; di < off[b + 1]; di++) {
            int g = divs[di], u = b / g;
            for (int v = u + 1; v <= T; v++) {
                if (gcd(u, v) != 1) continue;
                int c = g * v;
                if (dp[b] + 1 > dp[c]) dp[c] = dp[b] + 1;
            }
        }
    }
    int answer = dp[X];
    free(dp); free(dcnt); free(off); free(divs); free(cur);
    return answer;
}

int main(void) {
    /* The reviewer's separating example first. */
    int v112 = solve_forward(112);
    printf("independent forward DP: max A(112) = %d (expected 17)\n", v112);
    if (v112 != 17) return 1;

    FILE *f = fopen("table.csv", "r");
    if (!f) { perror("table.csv"); return 1; }
    char line[256];
    if (!fgets(line, sizeof line, f)) return 1; /* header */
    int rows = 0;
    while (fgets(line, sizeof line, f)) {
        int x, claimed;
        if (sscanf(line, "%d,%d", &x, &claimed) != 2) continue;
        int got = solve_forward(x);
        printf("independent forward DP: max A(%d) = %d (table %d)\n", x, got, claimed);
        if (got != claimed) { fclose(f); return 1; }
        rows++;
    }
    fclose(f);
    if (rows != 4) { fprintf(stderr, "expected 4 table rows, got %d\n", rows); return 1; }
    printf("independent_check OK\n");
    return 0;
}

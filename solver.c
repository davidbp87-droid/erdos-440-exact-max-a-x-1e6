/* Erdős #440: exact maximum of A(x) for x = 10^3, 10^4, 10^5, 10^6.
 *
 * A(x) counts ALL indices i with lcm(a_i, a_{i+1}) <= x in an infinite
 * strictly increasing sequence of positive integers.  Bad pairs
 * (lcm > x) are allowed between good pairs; they simply do not count.
 * (The original version of this package maximised only over unbroken
 * good chains, which undercounts; see FOLLOWUP.md.)
 *
 * Reduction: a good pair has both terms <= x, so only the terms <= x
 * matter, and any finite increasing sequence of terms <= x extends to
 * an infinite sequence (append terms > x) with the same count.
 *
 * DP: dp[b] = maximum number of good pairs in an increasing sequence
 * ending exactly at b (1 <= b <= x).  Then
 *     dp[1] = 0,
 *     dp[b] = max_{a < b} ( dp[a] + [lcm(a,b) <= x] ).
 * dp is nondecreasing (append b to an optimal sequence ending at b-1),
 * so this equals
 *     dp[b] = max( dp[b-1], 1 + max_{a < b, lcm(a,b) <= x} dp[a] ):
 * if some a attaining dp[b-1] is bad against b the first term is
 * attained; otherwise that a is good and the second term is dp[b-1]+1.
 * The answer is dp[x].
 *
 * Good predecessors a of b are enumerated as a = g*u where g | b,
 * v = b/g, u < v, u <= x/b, gcd(u,v) = 1; then gcd(a,b) = g and
 * lcm(a,b) = g*u*v <= x, and every good predecessor arises uniquely
 * this way (g = gcd(a,b)).
 *
 * Witness reconstruction: parent[b] is either a good predecessor a
 * with dp[b] = dp[a] + 1, or (when dp[b] = dp[b-1]) the earliest index
 * attaining dp[b], which must be bad against b (else dp[b] would be
 * one larger).  Following parents from the earliest index attaining
 * dp[x] gives an optimal sequence whose good pairs are recounted
 * before printing.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static int gcd(int a, int b) { while (b) { int t = a % b; a = b; b = t; } return a; }

static long long lcm_ll(int a, int b) { return (long long)a / gcd(a, b) * b; }

/* Returns max A(X); writes an optimal sequence into seq_out (capacity
 * X+1), its length into *len_out, bad-pair count into *bad_out. */
static int solve(int X, int *seq_out, int *len_out, int *bad_out) {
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

    int *dp = calloc(X + 1, sizeof(int));
    int *parent = calloc(X + 1, sizeof(int));
    int *first_at = malloc((X + 2) * sizeof(int)); /* earliest b with dp[b]=k */
    for (int k = 0; k <= X + 1; k++) first_at[k] = 0;
    first_at[0] = 1;

    for (int b = 2; b <= X; b++) {
        int T = X / b;
        int best_good = -1, best_a = 0;
        for (int di = off[b]; di < off[b + 1]; di++) {
            int g = divs[di], v = b / g;
            int umax = T < v - 1 ? T : v - 1;
            for (int u = 1; u <= umax; u++) {
                if (gcd(u, v) != 1) continue;
                int a = g * u;
                if (dp[a] > best_good) { best_good = dp[a]; best_a = a; }
            }
        }
        if (best_good + 1 > dp[b - 1]) {
            dp[b] = best_good + 1;
            parent[b] = best_a;
            if (lcm_ll(best_a, b) > X) { fprintf(stderr, "internal: good parent bad\n"); exit(1); }
            if (!first_at[dp[b]]) first_at[dp[b]] = b;
        } else {
            dp[b] = dp[b - 1];
            parent[b] = first_at[dp[b]]; /* < b, and bad against b */
            if (parent[b] >= b || lcm_ll(parent[b], b) <= X) {
                fprintf(stderr, "internal: bridge parent wrong at b=%d\n", b);
                exit(1);
            }
        }
    }

    int answer = dp[X];
    int end = first_at[answer];
    int c = 0;
    for (int b = end; b; b = parent[b]) seq_out[c++] = b;
    for (int i = 0; i < c / 2; i++) {
        int t = seq_out[i]; seq_out[i] = seq_out[c - 1 - i]; seq_out[c - 1 - i] = t;
    }
    int good = 0, bad = 0;
    for (int i = 0; i + 1 < c; i++) {
        if (seq_out[i] >= seq_out[i + 1]) { fprintf(stderr, "internal: not increasing\n"); exit(1); }
        if (lcm_ll(seq_out[i], seq_out[i + 1]) <= X) good++; else bad++;
    }
    if (good != answer) { fprintf(stderr, "internal: witness recount %d != %d\n", good, answer); exit(1); }
    *len_out = c;
    *bad_out = bad;
    free(dcnt); free(off); free(divs); free(cur); free(dp); free(parent); free(first_at);
    return answer;
}

int main(void) {
    int Xs[] = {1000, 10000, 100000, 1000000};
    FILE *sf = fopen("sequences.txt", "w");
    if (!sf) { perror("sequences.txt"); return 1; }
    printf("x,max_A,terms,bad_pairs,end,ratio\n");
    for (int t = 0; t < 4; t++) {
        int X = Xs[t], len = 0, bad = 0;
        int *seq = malloc((X + 1) * sizeof(int));
        int best = solve(X, seq, &len, &bad);
        printf("%d,%d,%d,%d,%d,%.6f\n", X, best, len, bad, seq[len - 1],
               best / sqrt((double)X));
        fprintf(sf, "x=%d", X);
        for (int i = 0; i < len; i++) fprintf(sf, " %d", seq[i]);
        fprintf(sf, "\n");
        free(seq);
    }
    fclose(sf);
    return 0;
}

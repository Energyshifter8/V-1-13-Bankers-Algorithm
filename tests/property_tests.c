/*
 * property_tests.c - randomized tests for the banker's algorithm core.
 *
 * 1. Safety vs. brute force: for many random small states, bank_is_safe()
 *    must agree with an exhaustive search over every finishing order, and
 *    the sequence it returns must really be a safe sequence.
 * 2. Invariants over long random RQ/RL runs that start in a safe state:
 *      - the state stays safe after every granted request (deadlock
 *        avoidance never lets the system into an unsafe state);
 *      - a denied request leaves the state unchanged;
 *      - Available + sum(Allocation) stays equal to the total;
 *      - Need = Max - Allocation and no value becomes negative.
 *
 * The random generator is seeded, so every run is reproducible:
 *     ./bin/property_tests [seed]          (default seed 2026)
 */
#include "../src/core/banker.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static unsigned long rng_state;

/* xorshift64: small, fast and identical on every platform */
static unsigned long next_rand(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 7;
    rng_state ^= rng_state << 17;
    return rng_state;
}

static int rnd(int lo, int hi) /* inclusive */
{
    return lo + (int)(next_rand() % (unsigned long)(hi - lo + 1));
}

static int failures, checks;

#define CHECK(cond, ...)                                                \
    do {                                                                \
        checks++;                                                       \
        if (!(cond)) {                                                  \
            if (failures++ < 10) {                                      \
                printf("  FAIL %s:%d: %s: ", __FILE__, __LINE__, #cond); \
                printf(__VA_ARGS__);                                    \
                putchar('\n');                                          \
            }                                                           \
        }                                                               \
    } while (0)

/* Exhaustive search: is there any order in which every customer finishes? */
static int brute_safe(const bank_t *b, int work[], int finished)
{
    if (finished == (1 << b->n) - 1)
        return 1;
    for (int i = 0; i < b->n; i++) {
        if (finished & (1 << i))
            continue;
        int ok = 1;
        for (int j = 0; j < b->m; j++)
            if (b->need[i][j] > work[j])
                ok = 0;
        if (!ok)
            continue;
        int next[MAX_RESOURCES];
        for (int j = 0; j < b->m; j++)
            next[j] = work[j] + b->allocation[i][j];
        if (brute_safe(b, next, finished | (1 << i)))
            return 1;
    }
    return 0;
}

/* Replay a sequence and check that it really lets everyone finish. */
static int sequence_is_safe(const bank_t *b, const int seq[], int len)
{
    int work[MAX_RESOURCES], seen[MAX_CUSTOMERS] = {0};
    if (len != b->n)
        return 0;
    memcpy(work, b->available, sizeof(work));
    for (int k = 0; k < len; k++) {
        int i = seq[k];
        if (i < 0 || i >= b->n || seen[i])
            return 0;
        seen[i] = 1;
        for (int j = 0; j < b->m; j++)
            if (b->need[i][j] > work[j])
                return 0;
        for (int j = 0; j < b->m; j++)
            work[j] += b->allocation[i][j];
    }
    return 1;
}

static void random_state(bank_t *b, int n, int m, int maxv)
{
    bank_init(b, n, m);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) {
            b->maximum[i][j] = rnd(0, maxv);
            b->allocation[i][j] = rnd(0, b->maximum[i][j]);
        }
    for (int j = 0; j < m; j++)
        b->available[j] = rnd(0, maxv);
    bank_update_need(b);
}

static void test_safety_vs_brute_force(int states)
{
    int safe_count = 0, before = failures;
    for (int t = 0; t < states; t++) {
        bank_t b;
        /* separate statements: the evaluation order of function arguments
         * is unspecified, so rnd() calls inside one call would give
         * different states with different compilers */
        int n = rnd(1, 7);
        int m = rnd(1, 4);
        int maxv = rnd(1, 9);
        random_state(&b, n, m, maxv);
        int seq[MAX_CUSTOMERS], len;
        int got = bank_is_safe(&b, seq, &len, NULL, NULL);
        int work[MAX_RESOURCES];
        memcpy(work, b.available, sizeof(work));
        int want = brute_safe(&b, work, 0);
        CHECK(got == want, "state %d: bank_is_safe=%d brute force=%d", t,
              got, want);
        if (got) {
            safe_count++;
            CHECK(sequence_is_safe(&b, seq, len),
                  "state %d: returned sequence is not safe", t);
        }
    }
    printf("[%s] safety == brute force on %d random states "
           "(%d safe, %d unsafe)\n", failures == before ? "PASS" : "FAIL",
           states, safe_count, states - safe_count);
}

static void totals(const bank_t *b, int total[])
{
    for (int j = 0; j < b->m; j++) {
        total[j] = b->available[j];
        for (int i = 0; i < b->n; i++)
            total[j] += b->allocation[i][j];
    }
}

static void test_invariants(int runs, int steps)
{
    long granted = 0, denied = 0, released = 0;
    int before_all = failures;
    for (int r = 0; r < runs; r++) {
        bank_t b;
        /* start from a safe state: Allocation = 0 and Available >= Max */
        int n = rnd(1, 10);
        int m = rnd(1, 5);
        bank_init(&b, n, m);
        for (int i = 0; i < n; i++)
            for (int j = 0; j < m; j++)
                b.maximum[i][j] = rnd(0, 8);
        for (int j = 0; j < m; j++) {
            int big = 0;
            for (int i = 0; i < n; i++)
                if (b.maximum[i][j] > big)
                    big = b.maximum[i][j];
            b.available[j] = big + rnd(0, 6);
        }
        bank_update_need(&b);
        int total0[MAX_RESOURCES];
        totals(&b, total0);

        for (int s = 0; s < steps; s++) {
            int c = rnd(0, n - 1), v[MAX_RESOURCES];
            bank_t before = b;
            if (rnd(0, 2) != 0) { /* request (2/3 of the time) */
                for (int j = 0; j < m; j++)
                    v[j] = rnd(0, b.need[c][j]);
                bank_status_t st = bank_request(&b, c, v);
                if (st == BANK_OK) {
                    granted++;
                    CHECK(bank_is_safe(&b, NULL, NULL, NULL, NULL),
                          "run %d step %d: unsafe after a grant", r, s);
                } else {
                    denied++;
                    CHECK(st == BANK_ERR_UNAVAILABLE || st == BANK_ERR_UNSAFE,
                          "run %d step %d: unexpected status %d", r, s, st);
                    CHECK(memcmp(&before, &b, sizeof(b)) == 0,
                          "run %d step %d: denied request changed state", r,
                          s);
                }
            } else { /* release part of what c holds */
                for (int j = 0; j < m; j++)
                    v[j] = rnd(0, b.allocation[c][j]);
                CHECK(bank_release(&b, c, v) == BANK_OK,
                      "run %d step %d: valid release denied", r, s);
                released++;
            }

            int total[MAX_RESOURCES];
            totals(&b, total);
            CHECK(memcmp(total, total0, sizeof(int) * m) == 0,
                  "run %d step %d: total changed", r, s);
            for (int i = 0; i < n; i++)
                for (int j = 0; j < m; j++) {
                    CHECK(b.need[i][j] == b.maximum[i][j] - b.allocation[i][j],
                          "run %d step %d: need != max - alloc", r, s);
                    CHECK(b.need[i][j] >= 0 && b.allocation[i][j] >= 0,
                          "run %d step %d: negative value", r, s);
                }
            for (int j = 0; j < m; j++)
                CHECK(b.available[j] >= 0, "run %d step %d: available < 0",
                      r, s);
        }
    }
    printf("[%s] invariants over %d runs x %d steps "
           "(%ld granted, %ld denied, %ld released)\n",
           failures == before_all ? "PASS" : "FAIL", runs, steps, granted,
           denied, released);
}

int main(int argc, char *argv[])
{
    unsigned long seed = argc > 1 ? strtoul(argv[1], NULL, 10) : 2026;
    rng_state = seed ? seed : 1;
    printf("property tests, seed %lu\n", seed);

    test_safety_vs_brute_force(20000);
    test_invariants(300, 400);

    printf("%d checks, %d failed\n", checks, failures);
    return failures == 0 ? 0 : 1;
}

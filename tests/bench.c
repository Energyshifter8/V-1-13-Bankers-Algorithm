/*
 * bench.c - running time of the safety and resource-request algorithms.
 *
 * Worst case for bank_is_safe(): customers can only finish in reverse
 * order (T(n-1) first, then T(n-2), ...), so every pass over 0..n-1
 * finishes exactly one customer and n(n+1)/2 Need <= Work checks of m
 * values are made, i.e. the O(m x n^2) bound of Section 8.6.3.1.
 *
 *     make bench
 */
#define _POSIX_C_SOURCE 200809L

#include "../src/core/banker.h"

#include <stdio.h>
#include <time.h>

static double now(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec / 1e9;
}

/* Available = 1, Allocation_i = 1, Need_i = n - i for every resource */
static void worst_case(bank_t *b, int n, int m)
{
    bank_init(b, n, m);
    for (int j = 0; j < m; j++) {
        b->available[j] = 1;
        for (int i = 0; i < n; i++) {
            b->allocation[i][j] = 1;
            b->maximum[i][j] = 1 + (n - i);
        }
    }
    bank_update_need(b);
}

static long checks_made;
static void count(const bank_t *b, int c, int ok, const int w[], void *ctx)
{
    (void)b; (void)c; (void)ok; (void)w; (void)ctx;
    checks_made++;
}

static volatile int sink;

int main(void)
{
    static const int sizes[][2] = {
        {5, 3}, {8, 4}, {16, 4}, {16, 16}, {32, 4}, {32, 16},
    };
    int count_sizes = (int)(sizeof(sizes) / sizeof(sizes[0]));

    printf("%4s %4s %12s %14s %16s\n", "n", "m", "checks", "safety (us)",
           "request (us)");
    for (int k = 0; k < count_sizes; k++) {
        int n = sizes[k][0], m = sizes[k][1];
        bank_t b;
        worst_case(&b, n, m);

        int seq[MAX_CUSTOMERS], len;
        checks_made = 0;
        if (!bank_is_safe(&b, seq, &len, count, NULL) || seq[0] != n - 1) {
            printf("error: worst-case state is not built correctly\n");
            return 1;
        }

        /* repeat until at least 0.2 s have passed */
        long iters = 0;
        double t0 = now(), t;
        do {
            for (int r = 0; r < 1000; r++)
                sink += bank_is_safe(&b, NULL, NULL, NULL, NULL);
            iters += 1000;
            t = now() - t0;
        } while (t < 0.2);
        double safety_us = t / iters * 1e6;

        /* a request by T(n-1) of one instance of A: granted, then released */
        int one[MAX_RESOURCES] = {1};
        iters = 0;
        t0 = now();
        do {
            for (int r = 0; r < 1000; r++) {
                sink += bank_request(&b, n - 1, one);
                bank_release(&b, n - 1, one);
            }
            iters += 1000;
            t = now() - t0;
        } while (t < 0.2);
        double request_us = t / iters * 1e6;

        printf("%4d %4d %12ld %14.3f %16.3f\n", n, m, checks_made, safety_us,
               request_us);
    }
    return 0;
}

#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <time.h>

/* Include all modules */
#include "config.h"
#include "matrix.h"
#include "compute.h"
#include "stats.h"
#include "display.h"

#define MAX_THREADS 256

int main(int argc, char *argv[]) {

    /* ── Step 1: Load configuration ─────────────────────────── */
    AppConfig cfg;
    if (config_load_from_args(argc, argv, &cfg) != 0)
        return 1;
    config_print(&cfg);

    /* ── Step 2: Create and fill the matrix ──────────────────── */
    Matrix *m = matrix_create(cfg.rows, cfg.cols);
    if (!m) {
        fprintf(stderr, "Error: could not allocate matrix\n");
        return 1;
    }
    matrix_fill(m);

    if (cfg.verbose)
        matrix_print(m);

    /* ── Step 3: Run parallel computation ────────────────────── */
    ThreadArg args[MAX_THREADS];

    struct timeval t_start, t_end;
    clock_t c_start, c_end;

    gettimeofday(&t_start, NULL);
    c_start = clock();

    long totalSum = compute_parallel_sum(m, cfg.nThreads, args);

    gettimeofday(&t_end, NULL);
    c_end = clock();

    /* ── Step 4: Calculate timing ────────────────────────────── */
    double wallTime = (t_end.tv_sec  - t_start.tv_sec)
                    + (t_end.tv_usec - t_start.tv_usec) / 1e6;
    double cpuTime  = (double)(c_end - c_start) / CLOCKS_PER_SEC;
    double cpuPct   = (cpuTime / wallTime) * 100.0;

    /* ── Step 5: Compute statistics ──────────────────────────── */
    Stats s = stats_compute(m, totalSum);

    /* ── Step 6: Display dashboard ───────────────────────────── */
    display_dashboard(&s, &cfg, wallTime, cpuPct);

    /* ── Step 7: Clean up ────────────────────────────────────── */
    matrix_free(m);

    return 0;
}

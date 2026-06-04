#include "config.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int config_load_from_args(int argc, char **argv, AppConfig *cfg) {
    /* Set safe defaults first */
    cfg->nThreads     = 4;
    cfg->rows         = 10000;
    cfg->cols         = 10000;
    cfg->sensorFreqHz = 1;
    cfg->verbose      = 0;

    /* Parse command line:
       Usage: ./monitor <nThreads> <matrixSize> [verbose] */
    if (argc < 3) {
        fprintf(stderr,
            "Usage: %s <nThreads> <matrixSize> [verbose=0|1]\n",
            argv[0]);
        return -1;
    }

    cfg->nThreads = atoi(argv[1]);
    cfg->rows     = atoi(argv[2]);
    cfg->cols     = atoi(argv[2]);  /* square matrix */

    if (argc >= 4)
        cfg->verbose = atoi(argv[3]);

    /* Validate */
    if (cfg->nThreads < 1) {
        fprintf(stderr, "Error: nThreads must be >= 1\n");
        return -1;
    }
    if (cfg->rows < 1) {
        fprintf(stderr, "Error: matrixSize must be >= 1\n");
        return -1;
    }
    if (cfg->nThreads > cfg->rows) {
        fprintf(stderr,
            "Warning: more threads than rows, "
            "capping threads to %d\n", cfg->rows);
        cfg->nThreads = cfg->rows;
    }

    return 0;
}

void config_print(const AppConfig *cfg) {
    printf("╔══════════════════════════════╗\n");
    printf("║     APPLICATION CONFIG       ║\n");
    printf("╠══════════════════════════════╣\n");
    printf("║ Threads     : %-14d ║\n", cfg->nThreads);
    printf("║ Matrix size : %dx%-9d ║\n", cfg->rows, cfg->cols);
    printf("║ Sensor freq : %-13dHz ║\n", cfg->sensorFreqHz);
    printf("║ Verbose     : %-14s ║\n", cfg->verbose ? "yes" : "no");
    printf("╚══════════════════════════════╝\n");
}

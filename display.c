#include "display.h"
#include <stdio.h>

void display_dashboard(const Stats *s, const AppConfig *cfg,
                       double wallTime, double cpuPercent) {
    printf("\n");
    printf("╔══════════════════════════════════════╗\n");
    printf("║     TEMPERATURE MONITORING SYSTEM    ║\n");
    printf("║          MANAGER DASHBOARD           ║\n");
    printf("╠══════════════════════════════════════╣\n");
    printf("║  Matrix size  : %dx%d              \n",
           cfg->rows, cfg->cols);
    printf("║  Threads used : %-5d                ║\n",
           cfg->nThreads);
    printf("╠══════════════════════════════════════╣\n");
    printf("║  TEMPERATURE STATISTICS              ║\n");
    printf("╠══════════════════════════════════════╣\n");
    printf("║  Total sum  : %-23ld ║\n", s->total);
    printf("║  Mean       : %-23.4f ║\n", s->mean);
    printf("║  Std Dev    : %-23.4f ║\n", s->stddev);
    printf("║  Variance   : %-23.4f ║\n", s->variance);
    printf("║  Min temp   : %-23ld ║\n", s->minVal);
    printf("║  Max temp   : %-23ld ║\n", s->maxVal);
    printf("╠══════════════════════════════════════╣\n");
    printf("║  PERFORMANCE                         ║\n");
    printf("╠══════════════════════════════════════╣\n");
    printf("║  Wall time  : %-8.4f s              ║\n", wallTime);
    printf("║  CPU usage  : %-8.1f %%             ║\n", cpuPercent);
    printf("╚══════════════════════════════════════╝\n");
}

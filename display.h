#ifndef DISPLAY_H
#define DISPLAY_H

#include "stats.h"
#include "config.h"

/* Print the full manager dashboard with all statistics. */
void display_dashboard(const Stats *s, const AppConfig *cfg,
                       double wallTime, double cpuPercent);

#endif /* DISPLAY_H */

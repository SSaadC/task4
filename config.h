#ifndef CONFIG_H
#define CONFIG_H

/* AppConfig holds ALL configurable parameters of the application.
   Instead of hardcoded #define values scattered everywhere,
   everything lives in one struct. */

typedef struct {
    int nThreads;        /* number of threads to use        */
    int rows;            /* number of matrix rows           */
    int cols;            /* number of matrix columns        */
    int sensorFreqHz;    /* how often sensors are polled    */
    int verbose;         /* 1 = print matrix, 0 = silent    */
} AppConfig;

/* Load configuration from command line arguments.
   Returns 0 on success, -1 on error. */
int config_load_from_args(int argc, char **argv, AppConfig *cfg);

/* Print the current configuration to stdout. */
void config_print(const AppConfig *cfg);

#endif /* CONFIG_H */

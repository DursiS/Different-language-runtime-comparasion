#include <time.h>
#include "timing.h"

#define PATH "Timing/spy.csv"

/*
Return and print the runtime of computing the mean for <n> points of data.
*/
double get_runtime(int points) {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    printf("\n== %d DATA POINTS ==\n", points);
    run(points, PATH);
    
    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec)
                + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("%f seconds\n\n", elapsed);
    return elapsed;
}

int main(void) {
    int points[4] = {5000, 50000, 500000, 2000000};
    for (int i = 0; i < 4; i++) { get_runtime(points[i]); }
}
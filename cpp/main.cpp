#include <iostream>
#include <chrono>
#include "timing.h"

#define PATH "../spy.csv"

/*
Return and print the runtime of computing the mean for <n> points of data.
*/
double get_runtime(int points) {
    auto start_time = std::chrono::steady_clock::now();

    printf("\n== %d DATA POINTS ==\n", points);
    run(points, PATH);
    
    auto end_time = std::chrono::steady_clock::now();

    auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(end_time - start_time).count();
    std::cout << (double (elapsed)) / 1000000.0 << " seconds\n\n";
    return elapsed;
}

int main(void) {
    std::vector<int> points {5000, 50000, 500000, 2000000};
    for (int p : points) { get_runtime(p); }
}
#define TIMING_H
#ifdef TIMING_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef enum {
    DATE,
    OPEN,
    HIGH,
    LOW,
    CLOSE,
    VOLUME,
    AVERAGE,
    BARCOUNT
} CSV;

/*
Return the amount of datapoints in the .csv file.
*/
int count_data_points(char *path) {
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("Trouble opening...\n");
        return 0;
    }

    int count = 0;
    char line[1024];
    fgets(line, 1024, file);  // ignore first line
    while (fgets(line, 1024, file) != NULL) { count += 1; }

    fclose(file);
    return count;
}

/*
Updates <arr> with <n> mid prices across all <n> data points in the .csv for <path>.
*/
void parse_data(float *arr, char *path, int n) {
    FILE *file = fopen(path, "r");
    if (file == NULL) { return; }

    char line[1024];
    int i = 0;
    fgets(line, 1024, file);  // ignore first line of headers
    while ((fgets(line, 1024, file) != NULL) && (i < n)) {
        strtok(line, ",");
        strtok(NULL, ",");

        char *high = strtok(NULL, ",");
        char *low = strtok(NULL, ",");
        float mid_price = (atof(high) + atof(low)) / 2;
        arr[i] = mid_price;
        i++;

        // printf("%d: high=%s low=%s mid=%f\n", i, high, low, mid_price);
    }

    fclose(file);
}

/*
Return the mean of floats in the array of size <n>.
*/
float get_mean(float *arr, int n) {
    float sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

/*
Compute the mean of a .csv file of SPY pricing data and print the result.
*/
void run(int points, char *path) {
    int n = count_data_points(path);
    float *arr = calloc(n, sizeof(float));
    
    parse_data(arr, path, points);
    float mean = get_mean(arr, points);

    printf("Mean: %f\n", mean);
    free(arr);
}

#endif
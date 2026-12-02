#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include "../../utils/string.c"


#define MAX_N 1000

void problem1(char* inputFilePath) {
    clock_t start = clock();

    FILE* inputFile = fopen(inputFilePath, "r");
    char* line = NULL;
    size_t lineCap = 0;
    ssize_t lineLen;

    int counts[MAX_N] = {};

    int endIdx;
    while ((lineLen = getline(&line, &lineCap, inputFile)) > 0) {
        long long n = parseNumber(line, 0, &endIdx);
        
        counts[n] += 1;
    }

    fclose(inputFile);

    int result = 1;
    int maxN;
    // Multiply the 3 most common ids.
    for (int run = 0; run < 3; run += 1) {
        int maxCount = 0;
        
        for (int n = 0; n < MAX_N; n += 1) {
            if (counts[n] > maxCount) {
                maxCount = counts[n];
                maxN = n;
            }
        }

        result *= maxN;
        // Make sure it doesn't get picked next loop.
        counts[maxN] = -1;
    }

    clock_t end = clock();
    printf("Problem 01: %d [%.2fms]\n", result, (double)(end - start) / CLOCKS_PER_SEC * 1000);
}

void problem2(char* inputFilePath) {
    clock_t start = clock();

    FILE* inputFile = fopen(inputFilePath, "r");
    char* line = NULL;
    size_t lineCap = 0;
    ssize_t lineLen;

    int counts[MAX_N] = {};

    int endIdx;
    while ((lineLen = getline(&line, &lineCap, inputFile)) > 0) {
        long long n = parseNumber(line, 0, &endIdx);
        
        counts[n] += 1;
    }

    fclose(inputFile);

    int result = 1;
    int minN;
    // Multiply the 3 most common ids.
    for (int run = 0; run < 3; run += 1) {
        int minCount = INT_MAX;
        
        for (int n = 0; n < MAX_N; n += 1) {
            if (counts[n] < minCount && counts[n] > 0) {
                minCount = counts[n];
                minN = n;
            }
        }

        result *= minN;
        // Make sure it doesn't get picked next loop.
        counts[minN] = INT_MAX;
    }

    clock_t end = clock();
    printf("Problem 01: %d [%.2fms]\n", result, (double)(end - start) / CLOCKS_PER_SEC * 1000);
}

/*
Usage: prog <input_file_path>
*/
int main(int argc, char** argv) {
    problem1(argv[1]);
    problem2(argv[1]);

    return 0;
}

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "../../utils/math.c"

#define R 0
#define O 1
#define Y 2
#define G 3
#define B 4
#define V 5


void problem1(char* inputFilePath) {
    clock_t start = clock();

    FILE* inputFile = fopen(inputFilePath, "r");
    char* waypoints = NULL;
    size_t lineCap = 0;
    ssize_t lineLen;
    lineLen = getline(&waypoints, &lineCap, inputFile);
    fclose(inputFile);

    int distance = 0;
    int lastWaypoint = R;
    int waypoint;
    for (int idx = 0; idx < lineLen - 1; idx += 1) {
        if (waypoints[idx] == 'r') waypoint = R;
        if (waypoints[idx] == 'o') waypoint = O;
        if (waypoints[idx] == 'y') waypoint = Y;
        if (waypoints[idx] == 'g') waypoint = G;
        if (waypoints[idx] == 'b') waypoint = B;
        if (waypoints[idx] == 'v') waypoint = V;

        // Handle the loop.
        if (waypoint <= lastWaypoint) {
            distance += 6 - (lastWaypoint - waypoint);
        } else {
            distance += waypoint - lastWaypoint;
        }

        lastWaypoint = waypoint;
    }

    clock_t end = clock();
    printf("Problem 01: %d [%.2fms]\n", distance, (double)(end - start) / CLOCKS_PER_SEC * 1000);
}

void problem2(char* inputFilePath) {
    clock_t start = clock();

    FILE* inputFile = fopen(inputFilePath, "r");
    char* waypoints = NULL;
    size_t lineCap = 0;
    ssize_t lineLen;
    lineLen = getline(&waypoints, &lineCap, inputFile);
    fclose(inputFile);

    int waypointCounts[6] = {0};

    // Collect the counts of all the waypoints.
    for (int idx = 0; idx < lineLen - 1; idx += 1) {
        if (waypoints[idx] == 'r') waypointCounts[R] += 1;
        if (waypoints[idx] == 'o') waypointCounts[O] += 1;
        if (waypoints[idx] == 'y') waypointCounts[Y] += 1;
        if (waypoints[idx] == 'g') waypointCounts[G] += 1;
        if (waypoints[idx] == 'b') waypointCounts[B] += 1;
        if (waypoints[idx] == 'v') waypointCounts[V] += 1;
    }

    int distance = 0;
    int lastWaypoint = R;
    for (int idx = 0; idx < 5; idx += 1) {
        // If there are more available waypoints matching where the bot is currently at, consume them all.
        if (waypointCounts[lastWaypoint] > 0) {
            distance += 6 * waypointCounts[lastWaypoint];
            waypointCounts[lastWaypoint] = 0;
        }

        // Find the best next waypoint, looking back.
        for (int lookback = 1; lookback < 5; lookback += 1) {
            int candidateWaypoint = mod((lastWaypoint - lookback), 6);

            if (waypointCounts[candidateWaypoint] > 0) {
                distance += 6 - lookback;
                waypointCounts[candidateWaypoint] -= 1;
                lastWaypoint = candidateWaypoint;
                break;
            }
        }
    }


    clock_t end = clock();
    printf("Problem 02: %d [%.2fms]\n", distance, (double)(end - start) / CLOCKS_PER_SEC * 1000);
}

/*
Usage: prog <input_file_path>
*/
int main(int argc, char** argv) {
    problem1(argv[1]);
    problem2(argv[1]);

    return 0;
}

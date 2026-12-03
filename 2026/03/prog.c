#include <stdio.h>
#include <string.h>
#include <time.h>

// Much bigger than the input size so I don't have to bound check in the positive direction below (I'm lazy).
#define INPUT_MAX_SIZE 500

#define TREE '#'

void problem1(char* inputFilePath) {
    clock_t start = clock();

    FILE* inputFile = fopen(inputFilePath, "r");
    char* line = NULL;
    size_t lineCap = 0;
    ssize_t lineLen;

    // Build the map / get its size.
    char map[INPUT_MAX_SIZE][INPUT_MAX_SIZE];
    int rows = 0, cols = 0;
    while ((lineLen = getline(&line, &lineCap, inputFile)) > 0) {
        for (int col = 0; col < lineLen - 1; col += 1) map[rows][col] = line[col];

        cols = lineLen - 1;  // -1 get rid of the \n at the end.
        rows += 1;
    }

    fclose(inputFile);

    // Look through the map. When a TREE is found, look further down the row to see if another TREE is there and at the
    // two vertexes.
    int squares = 0;
    for (int r = 0; r < rows; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            if (map[r][c] != TREE) continue;

            for (int offset = 1; offset < cols - c; offset += 1) {
                if (map[r][c + offset] == TREE && map[r + offset][c] == TREE && map[r + offset][c + offset] == TREE) {
                    squares += 1;
                }
            }
        }
    }

    clock_t end = clock();
    printf("Problem 01: %d [%.2fms]\n", squares, (double)(end - start) / CLOCKS_PER_SEC * 1000);
}

void problem2(char* inputFilePath) {
    clock_t start = clock();

    FILE* inputFile = fopen(inputFilePath, "r");
    char* line = NULL;
    size_t lineCap = 0;
    ssize_t lineLen;

    // Build the map / get its size.
    char map[INPUT_MAX_SIZE][INPUT_MAX_SIZE];
    int rows = 0, cols = 0;
    while ((lineLen = getline(&line, &lineCap, inputFile)) > 0) {
        for (int col = 0; col < lineLen - 1; col += 1) map[rows][col] = line[col];

        cols = lineLen - 1;  // -1 get rid of the \n at the end.
        rows += 1;
    }

    fclose(inputFile);

    // Very similar to part 1, but instead of a single offset, we calculate the row and col offset from the starting
    // TREE to a found TREE, and then use those to check the other two vertexes for TREEs. To avoid double counting the
    // same square, when we first find a TREE, only scan for TREEs to the bottom and right to determine the offsets.
    int squares = 0;
    for (int r = 0; r < rows; r += 1) {
        for (int c = 0; c < cols; c += 1) {
            if (map[r][c] != TREE) continue;
            int rOffset, cOffset;
            for (int rScan = r; rScan < rows; rScan += 1) {
                for (int cScan = c + 1; cScan < cols; cScan += 1) {
                    if (map[rScan][cScan] != TREE) continue;

                    rOffset = rScan - r;
                    cOffset = cScan - c;

                    // Negative index OOB check
                    if (c - rOffset < 0 || cScan - rOffset < 0) continue;

                    if (map[r+cOffset][c-rOffset] == TREE && map[rScan + cOffset][cScan - rOffset] == TREE) {
                        squares += 1;
                    }
                }
            }
        }
    }

    clock_t end = clock();
    printf("Problem 02: %d [%.2fms]\n", squares, (double)(end - start) / CLOCKS_PER_SEC * 1000);
}

/*
Usage: prog <input_file_path>
*/
int main(int argc, char** argv) {
    problem1(argv[1]);
    problem2(argv[1]);

    return 0;
}

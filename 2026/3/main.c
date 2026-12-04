#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h> // technically not needed in C23 but the import prevents a red squiggly in vscode

// hardcoding the input size...
#define MAX_ROWS 141
#define MAX_COLS 141

int main(void) {
    FILE *fp = fopen("input.txt", "r");
    if (!fp) {
        perror("Failed to open file");
        return 1;
    }

    int grid[MAX_ROWS][MAX_COLS] = {0};
    // +2 accounts for '\n' (or '\r\n') and '\0'
    char line[MAX_COLS + 2]; 
    int rows = 0;
    int cols = 0;

    while (rows < MAX_ROWS && fgets(line, sizeof(line), fp)) {
        // Strip trailing \n or \r\n safely across Windows/Linux
        line[strcspn(line, "\r\n")] = '\0';

        int len = (int)strlen(line);
        if (len == 0) continue; // Skip blank trailing lines
        if (rows == 0) cols = len;

        for (int c = 0; c < cols; c++) {
            grid[rows][c] = (line[c] == '#') ? 1 : 0;
        }
        rows++;
    }
    fclose(fp);

    // Verify by printing the populated array
    // for (int r = 0; r < rows; r++) {
    //     for (int c = 0; c < cols; c++) {
    //         printf("%d ", grid[r][c]);
    //     }
    //     printf("\n");
    // }

    int num_squares = 0;
    for (int r0 = 0; r0 < rows; r0++) {
        for (int c0 = 0; c0 < cols; c0++) {
            if (grid[r0][c0] == 1) {
                for (int r1 = r0 + 1; r1 < rows; r1++) {
                    for (int c1 = c0 + 1; c1 < cols; c1++) {
                        if ((r1 - r0) == (c1 - c0)) {
                            if ((grid[r0][c1] == 1) & (grid[r1][c0] == 1) & (grid[r1][c1] == 1)) {
                                num_squares += 1;
                            }
                        }
                    }
                }
            }
        }
    }

    printf("Part I: %d\n", num_squares);

    num_squares = 0;
    // For each starting position
    for (int r0 = 0; r0 < rows; r0++) {
        for (int c0 = 0; c0 < cols; c0++) {
            // For each square size
            for (int s = 0; s < cols - c0; s++) {
                if ((r0 + s < rows) & (c0 + s < cols)) {
                    // For each possible rotation
                    for (int rot = 0; rot < s; rot++) {
                        // Check if there's a square
                        if (grid[r0][c0 + rot] == 1) {
                            if (grid[r0 + rot][c0 + s] == 1) {
                                if (grid[r0 + s][c0 + s - rot] == 1) {
                                    if (grid[r0 + s - rot][c0] == 1) {
                                        num_squares += 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    printf("Part II: %d\n", num_squares);

    return 0;
}

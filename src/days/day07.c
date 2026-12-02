#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MANIFOLD_ROWS 142
#define MAX_MANIFOLD_COLS 142

typedef struct Manifold {
    char rows[MAX_MANIFOLD_ROWS][MAX_MANIFOLD_COLS];
    unsigned row_count;
    unsigned col_count;
} Manifold;

void read_manifold(Manifold* manifold) {
    FILE* fp = fopen("inputs/day07.txt", "r");
    if (!fp) {
        perror("fopen");
        return;
    }

    size_t row = 0;
    while (row < MAX_MANIFOLD_ROWS &&
           fgets(manifold->rows[row], MAX_MANIFOLD_COLS + 1, fp)) {
        char* line = manifold->rows[row];
        line[strcspn(line, "\n")] = '\0';  // remove newline
        row++;
    }
    manifold->row_count = row;
    manifold->col_count = strlen(manifold->rows[0]);

    fclose(fp);
}

void part1(Manifold* manifold) {
    long splits = 0;

    char beam[MAX_MANIFOLD_ROWS];
    strcpy(beam, manifold->rows[0]);

    for (size_t row = 1; row < manifold->row_count; row++) {
        for (size_t col = 0; col < manifold->col_count; col++) {
            if (manifold->rows[row][col] == '^' && beam[col] != '.') {
                if (col != 0) beam[col - 1] = '|';
                if (col != manifold->col_count - 1) beam[col + 1] = '|';
                beam[col] = '.';
                splits++;
            }
        }
        // printf("%s\n", beam);
    }

    printf("splits: %ld\n", splits);
}

void part2(Manifold* manifold) {
    unsigned long timelines = 1;

    unsigned long beam[MAX_MANIFOLD_ROWS];
    for (size_t col = 0; col < manifold->col_count; col++) {
        beam[col] = manifold->rows[0][col] == 'S' ? 1 : 0;
    }

    for (size_t row = 1; row < manifold->row_count; row++) {
        for (size_t col = 0; col < manifold->col_count; col++) {
            if (manifold->rows[row][col] == '^' && beam[col] != 0) {
                if (col != 0) beam[col - 1] += beam[col];
                if (col != manifold->col_count - 1) beam[col + 1] += beam[col];
                timelines += beam[col];
                beam[col] = 0;
            }
            // printf("%*ld", 4, beam[col]);
        }
        // printf("\n");
    }

    printf("timelines: %ld\n", timelines);
}

int main() {
    Manifold manifold;
    read_manifold(&manifold);
    part1(&manifold);
    part2(&manifold);
}

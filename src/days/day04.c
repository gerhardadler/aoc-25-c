#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROLL_COLS 142
#define MAX_ROLL_ROWS 142

typedef struct RollDiagram {
    char rolls[MAX_ROLL_ROWS][MAX_ROLL_COLS];
    int row_count;
    int col_count;
} RollDiagram;

void read_roll_diagram(RollDiagram* roll_diagram) {
    FILE* fp = fopen("inputs/day04.txt", "r");
    if (!fp) {
        perror("fopen");
        return;
    }

    size_t row_count = 0;
    while (row_count < MAX_ROLL_ROWS &&
           fgets(roll_diagram->rolls[row_count], MAX_ROLL_COLS + 1, fp)) {
        char* line = roll_diagram->rolls[row_count];
        line[strcspn(line, "\n")] = '\0';  // remove newline
        row_count++;
    }

    roll_diagram->row_count = row_count;
    roll_diagram->col_count = strlen(roll_diagram->rolls[0]);

    fclose(fp);
}

bool is_valid_roll(RollDiagram* roll_diagram, int x, int y) {
    if (roll_diagram->rolls[y][x] == '.') return false;

    int adjacent_rolls = 0;

    int start_y = y == 0 ? y : y - 1;
    int start_x = x == 0 ? x : x - 1;
    int end_y = y == roll_diagram->row_count - 1 ? y : y + 1;
    int end_x = x == roll_diagram->col_count - 1 ? x : x + 1;

    for (int check_y = start_y; check_y <= end_y; check_y++) {
        for (int check_x = start_x; check_x <= end_x; check_x++) {
            if (check_x == x && check_y == y) continue;
            if (roll_diagram->rolls[check_y][check_x] == '@') adjacent_rolls++;
            if (adjacent_rolls >= 4) return false;
        }
    }

    return true;
}

void part1(RollDiagram* roll_diagram) {
    int accessable_rolls = 0;

    for (int y = 0; y < roll_diagram->row_count; y++) {
        for (int x = 0; x < roll_diagram->col_count; x++) {
            if (is_valid_roll(roll_diagram, x, y)) {
                accessable_rolls++;
                // printf("x");
            }
            // else {
            //     printf("%c", roll_diagram->rolls[y][x]);
            // }
        }
        // printf("\n");
    }

    printf("accessable_rolls: %d\n", accessable_rolls);
}

void part2(RollDiagram* roll_diagram) {
    int accessable_rolls = 0;

    int accessable_rolls_iteration = 0;
    do {
        accessable_rolls_iteration = 0;
        RollDiagram next_roll_diagram;
        next_roll_diagram.col_count = roll_diagram->col_count;
        next_roll_diagram.row_count = roll_diagram->row_count;

        for (int y = 0; y < roll_diagram->row_count; y++) {
            for (int x = 0; x < roll_diagram->col_count; x++) {
                if (is_valid_roll(roll_diagram, x, y)) {
                    accessable_rolls_iteration++;
                    // printf("x");
                    next_roll_diagram.rolls[y][x] = '.';
                } else {
                    // printf("%c", roll_diagram->rolls[y][x]);
                    next_roll_diagram.rolls[y][x] = roll_diagram->rolls[y][x];
                }
            }
            // printf("\n");
        }
        accessable_rolls += accessable_rolls_iteration;
        roll_diagram = &next_roll_diagram;

    } while (accessable_rolls_iteration != 0);

    printf("accessable_rolls: %d\n", accessable_rolls);
}

int main() {
    RollDiagram roll_diagram;
    read_roll_diagram(&roll_diagram);

    part1(&roll_diagram);
    part2(&roll_diagram);
}

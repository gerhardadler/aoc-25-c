#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUMBER_LENGTH 20
#define MAX_NUMBER_COUNT 4
#define MAX_PROBLEM_COUNT 1000

typedef enum Operation { ADD, MULTIPLY } Operation;

typedef struct Problem {
    int numbers[MAX_NUMBER_COUNT];
    Operation operation;
    int number_count;
} Problem;

typedef struct Problems {
    Problem problems[MAX_PROBLEM_COUNT];
    int length;
} Problems;

void read_problems(Problems* problems) {
    FILE* fp = fopen("inputs/day06.txt", "r");
    if (!fp) {
        perror("fopen");
        return;
    }

    char lines[MAX_NUMBER_COUNT + 1][4096];
    int line_count = 0;
    while (fgets(lines[line_count], sizeof(lines[line_count]), fp)) {
        line_count++;
    }

    char operation;
    int whitespace_length;
    int col = 0;

    while (sscanf(lines[line_count - 1] + col, "%c %n", &operation,
                  &whitespace_length) == 1) {
        // printf("%c %d\n", operation, whitespace_length);
        // getchar();
        Problem* problem = &problems->problems[problems->length];
        problem->operation = operation == '*' ? MULTIPLY : ADD;
        problem->number_count = whitespace_length - 1;

        for (int i = 0; i < problem->number_count; i++) {
            problem->numbers[i] = 0;
            for (int row = 0; row < line_count - 1; row++) {
                if (isdigit(lines[row][col + i])) {
                    problem->numbers[i] *= 10;
                    problem->numbers[i] += lines[row][col + i] - '0';
                }
            }
        }
        col += whitespace_length;
        problems->length++;
    }

    fclose(fp);
}

void part2(Problems* problems) {
    long sum = 0;

    for (int i = 0; i < problems->length; i++) {
        Problem* problem = &problems->problems[i];
        long solution = problem->numbers[0];
        printf("%d ", problem->numbers[0]);
        for (int j = 1; j < problem->number_count; j++) {
            printf("%d ", problem->numbers[j]);
            switch (problem->operation) {
                case MULTIPLY:
                    solution *= problem->numbers[j];
                    break;

                case ADD:
                    solution += problem->numbers[j];
                    break;
            }
        }
        printf("%ld\n", solution);
        sum += solution;
    }

    printf("sum: %ld\n", sum);
}

int main() {
    Problems problems;
    read_problems(&problems);
    part2(&problems);
}

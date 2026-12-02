#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUMBER_COUNT 4
#define MAX_PROBLEM_COUNT 1000

typedef enum Operation { ADD, MULTIPLY } Operation;

typedef struct Problem {
    int numbers[MAX_NUMBER_COUNT];
    Operation operation;
} Problem;

typedef struct Problems {
    Problem problems[MAX_PROBLEM_COUNT];
    int number_count;
    int length;
} Problems;

void read_problems(Problems* problems) {
    FILE* fp = fopen("inputs/day06.txt", "r");
    if (!fp) {
        perror("fopen");
        return;
    }

    char line[4096];
    int row = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (line[0] != '*' && line[0] != '+') {
            int col = 0;
            char* token = strtok(line, " ");
            while (token != NULL) {
                problems->problems[col].numbers[row] = atoi(token);
                token = strtok(NULL, " ");
                col++;
            }
        } else {
            // no more numbers
            problems->number_count = row;
            int col = 0;
            char* current = line;
            while (*current != '\0') {
                switch (*current) {
                    case '*':
                        problems->problems[col].operation = MULTIPLY;
                        col++;
                        break;
                    case '+':
                        problems->problems[col].operation = ADD;
                        col++;
                        break;
                }
                current++;
            }
            problems->length = col;
        }
        row++;
    }

    fclose(fp);
}

void part2(Problems* problems) {
    long sum = 0;

    for (int i = 0; i < problems->length; i++) {
        Problem* problem = &problems->problems[i];
        long solution = problem->numbers[0];
        printf("%d ", problem->numbers[0]);
        for (int j = 1; j < problems->number_count; j++) {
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
        sum += solution;
    }

    printf("sum: %ld\n", sum);
}

int main() {
    Problems problems;
    read_problems(&problems);
    part2(&problems);
}

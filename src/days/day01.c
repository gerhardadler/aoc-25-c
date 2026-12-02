#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct Instruction {
    char direction;  // L or R
    int amount;
    struct Instruction* next;
} Instruction;

int mod(int a, int b) {
    int r = a % b;
    return r < 0 ? r + b : r;
}

Instruction* create_instruction() {
    return (Instruction*)malloc(sizeof(Instruction));
}

Instruction* get_instructions() {
    Instruction* instructions = NULL;

    FILE* fp = fopen("inputs/day01.txt", "r");
    if (!fp) {
        perror("fopen");
        return NULL;
    }

    Instruction** current = &instructions;
    char line[8];
    while ((fgets(line, sizeof(line), fp))) {
        *current = create_instruction();
        Instruction* instruction = *current;
        sscanf(line, "%c%d", &(*current)->direction, &(*current)->amount);
        current = &instruction->next;
    }

    fclose(fp);
    return instructions;
}

void part1(Instruction* instructions) {
    int password = 0;

    int value = 50;
    Instruction* current = instructions;
    while (current != NULL) {
        if (current->direction == 'L') value -= current->amount;
        if (current->direction == 'R') value += current->amount;
        value = mod(value, 100);
        if (value == 0) password += 1;
        current = current->next;
    }

    printf("Password: %d\n", password);
}

void part2(Instruction* instructions) {
    int password = 0;

    int value = 50;
    Instruction* current = instructions;
    while (current != NULL) {
        if (current->direction == 'L') {
            int original_value = value;
            value -= current->amount;
            password += -value / 100;
            if (original_value > 0 && value <= 0) password += 1;  // cross 0
        };
        if (current->direction == 'R') {
            value += current->amount;
            password += value / 100;
        };
        value = mod(value, 100);
        current = current->next;
    }

    printf("Password: %d\n", password);
}

int main(int argc, char* argv[]) {
    Instruction* instructions = get_instructions();

    part1(instructions);
    part2(instructions);
}

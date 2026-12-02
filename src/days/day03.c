#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_BANK_SIZE 100
#define MAX_BANK_COUNT 200

typedef struct Bank {
    int batteries[MAX_BANK_SIZE];
    int length;
} Bank;

int read_banks(Bank banks[MAX_BANK_COUNT]) {
    FILE* fp = fopen("inputs/day03.txt", "r");
    if (!fp) {
        perror("fopen");
        return 0;
    }

    char line[4096];
    int line_count = 0;
    while ((fgets(line, sizeof(line), fp))) {
        Bank* bank = &banks[line_count];
        int col = 0;
        for (; col < MAX_BANK_SIZE; col++) {
            // break on first non digit
            if (line[col] < '0' || line[col] > '9') break;
            bank->batteries[col] = line[col] - '0';
        }
        bank->length = col;
        line_count++;
    }

    fclose(fp);
    return line_count;
}

void part1(Bank banks[MAX_BANK_COUNT], int bank_count) {
    int out = 0;

    for (int i = 0; i < bank_count; i++) {
        Bank* bank = &banks[i];
        int first_digit = 0;
        int first_digit_position;
        for (int j = 0; j < bank->length - 1; j++) {
            if (bank->batteries[j] > first_digit) {
                first_digit = bank->batteries[j];
                first_digit_position = j;
                if (first_digit == 9) break;
            }
        }
        int second_digit = 0;
        for (int j = first_digit_position + 1; j < bank->length; j++) {
            if (bank->batteries[j] > second_digit) {
                second_digit = bank->batteries[j];
                if (second_digit == 9) break;
            }
        }
        out += first_digit * 10 + second_digit;
    }

    printf("out: %d\n", out);
}

void part2(Bank banks[MAX_BANK_COUNT], int bank_count) {
    long long out = 0;

    for (int i = 0; i < bank_count; i++) {
        Bank* bank = &banks[i];
        long long bank_joltage = 0;
        int next_available_digit_position = 0;
        int highest_found_digit = 9;  // for performance
        for (int j = 0; j < 12; j++) {
            long long digit = 0;
            for (int w = next_available_digit_position;
                 w < bank->length - (11 - j); w++) {
                if (bank->batteries[w] > digit) {
                    digit = bank->batteries[w];
                    next_available_digit_position = w + 1;
                    if (digit > highest_found_digit) {
                        highest_found_digit = digit;
                    }
                    if (digit == highest_found_digit) break;
                }
            }
            for (int p = 0; p < 11 - j; p++) {
                digit *= 10;
            }
            bank_joltage += digit;
        }
        out += bank_joltage;
    }

    printf("out: %lld\n", out);
}

int main() {
    Bank banks[MAX_BANK_COUNT];
    int bank_count = read_banks(banks);

    part1(banks, bank_count);
    part2(banks, bank_count);
}

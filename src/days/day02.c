#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct IdRange {
    long start;
    long end;
} IdRange;

int read_id_ranges(IdRange* id_ranges) {
    FILE* fp = fopen("inputs/day02.txt", "r");
    if (!fp) {
        perror("fopen");
        return 0;
    }

    int i = 0;
    long start;
    long end;
    while ((fscanf(fp, "%ld-%ld,", &start, &end) == 2)) {
        IdRange id_range;
        id_range.start = start;
        id_range.end = end;
        id_ranges[i] = id_range;
        i++;
    }

    return i;
}

bool check_id(long id) {
    int digits[32];
    int i = 0;
    while (id > 0) {
        digits[i] = id % 10;
        id /= 10;
        i++;
    }
    if (i % 2 == 1) return false;
    for (int j = 0; j < i / 2; j++) {
        if (digits[j] != digits[i / 2 + j]) {
            return false;
        };
    }
    return true;
}

void part1(IdRange* id_ranges, int id_ranges_length) {
    long long sum = 0;

    for (long i = 0; i < id_ranges_length; i++) {
        IdRange id_range = id_ranges[i];
        for (long j = id_range.start; j <= id_range.end; j++) {
            if (check_id(j)) sum += j;
        }
    }

    printf("sum: %lld\n", sum);
}

bool check_id_2(long id) {
    int digits[32];
    int digits_length = 0;
    while (id > 0) {
        digits[digits_length] = id % 10;
        id /= 10;
        digits_length++;
    }
    bool repeating_found = false;
    for (int distance = 1; distance < digits_length; distance++) {
        if (digits[0] == digits[distance] && digits_length % distance == 0) {
            repeating_found = true;
            // try to disprove repeating found
            int repeat_count = digits_length / distance;
            for (int offset = 0; offset < distance; offset++) {
                for (int repeat = 0; repeat < repeat_count; repeat++) {
                    if (digits[offset] != digits[repeat * distance + offset])
                        repeating_found = false;
                }
            }
        }
    }
    return repeating_found;
}

void part2(IdRange* id_ranges, int id_ranges_length) {
    long long sum = 0;

    for (long i = 0; i < id_ranges_length; i++) {
        IdRange id_range = id_ranges[i];
        for (long j = id_range.start; j <= id_range.end; j++) {
            if (check_id_2(j)) sum += j;
        }
    }

    printf("sum: %lld\n", sum);
}

int main() {
    IdRange id_ranges[500];
    int id_ranges_length = read_id_ranges(id_ranges);
    part1(id_ranges, id_ranges_length);
    part2(id_ranges, id_ranges_length);
}

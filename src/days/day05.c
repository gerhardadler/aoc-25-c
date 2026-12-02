#define _POSIX_C_SOURCE 200809L

#include <limits.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ID_RANGE_COUNT 200
#define MAX_ID_COUNT 1200

typedef struct IdRange {
    long start;
    long end;
} IdRange;

typedef struct IdRanges {
    IdRange ranges[MAX_ID_RANGE_COUNT];
    int length;
} IdRanges;

typedef struct Ids {
    long ids[MAX_ID_COUNT];
    int length;
} Ids;

void read_data(IdRanges* id_ranges, Ids* ids) {
    FILE* fp = fopen("inputs/day05.txt", "r");
    if (!fp) {
        perror("fopen");
        return;
    }

    // read id ranges
    char line[4096];
    size_t i = 0;
    while (fgets(line, sizeof(line), fp) && line[0] != '\n') {
        IdRange id_range;
        sscanf(line, "%ld-%ld", &id_range.start, &id_range.end);
        id_ranges->ranges[i] = id_range;
        i++;
    }
    id_ranges->length = i;

    // read ids
    i = 0;
    while (fgets(line, sizeof(line), fp)) {
        sscanf(line, "%ld", &ids->ids[i]);
        i++;
    }
    ids->length = i;

    fclose(fp);
}

int is_fresh_ingredient(long id, IdRanges* id_ranges) {
    for (int i = 0; i < id_ranges->length; i++) {
        IdRange* id_range = &id_ranges->ranges[i];
        if (id >= id_range->start && id <= id_range->end) return 1;
    }
    return 0;
}

void part1(IdRanges* id_ranges, Ids* ids) {
    int fresh_ingredients = 0;

    for (int i = 0; i < ids->length; i++) {
        fresh_ingredients += is_fresh_ingredient(ids->ids[i], id_ranges);
    }

    printf("fresh_ingredients: %d\n", fresh_ingredients);
}

void add_without_overlaps(IdRange* old_id_range, IdRanges* new_id_ranges) {
    IdRange new_id_range;
    new_id_range.start = old_id_range->start;
    new_id_range.end = old_id_range->end;
    bool invalid = false;
    for (int j = 0; j < new_id_ranges->length; j++) {
        IdRange* prev_id_range = &new_id_ranges->ranges[j];
        // printf("%ld %ld\n", prev_id_range->start, prev_id_range->end);
        if (new_id_range.start >= prev_id_range->start &&
            new_id_range.start <= prev_id_range->end) {
            new_id_range.start = prev_id_range->end + 1;
        }
        if (new_id_range.end <= prev_id_range->end &&
            new_id_range.end >= prev_id_range->start) {
            new_id_range.end = prev_id_range->start - 1;
        }
        if (new_id_range.start >= prev_id_range->start &&
            new_id_range.end <= prev_id_range->end) {
            invalid = true;
            break;
        }
        if (new_id_range.start <= prev_id_range->start &&
            new_id_range.end >= prev_id_range->end) {
            // invalidate old id_range
            prev_id_range->start = -1;
            prev_id_range->end = -1;
        }
    }
    if (invalid) return;
    // printf("%ld %ld\n", new_id_range.start, new_id_range.end);
    new_id_ranges->ranges[new_id_ranges->length] = new_id_range;
    new_id_ranges->length++;
}

void remove_overlaps(IdRanges* old_id_ranges, IdRanges* new_id_ranges) {
    // may add ranges with -1, -1, which are invalid
    new_id_ranges->length = 0;
    for (int i = 0; i < old_id_ranges->length; i++) {
        IdRange* old_id_range = &old_id_ranges->ranges[i];
        add_without_overlaps(old_id_range, new_id_ranges);
    }
}

void part2(IdRanges* id_ranges) {
    long all_fresh_ingredients = 0;
    IdRanges new_id_ranges;
    remove_overlaps(id_ranges, &new_id_ranges);
    for (int i = 0; i < new_id_ranges.length; i++) {
        IdRange* new_id_range = &new_id_ranges.ranges[i];
        if (new_id_range->start == -1) continue;
        all_fresh_ingredients += new_id_range->end - new_id_range->start + 1;
    }
    printf("all_fresh_ingredients: %ld\n", all_fresh_ingredients);
}

int main() {
    IdRanges id_ranges;
    Ids ids;
    read_data(&id_ranges, &ids);

    part1(&id_ranges, &ids);
    part2(&id_ranges);
}

#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TILE_COUNT 496

typedef struct Tile {
    long x, y;
} Tile;

typedef struct Tiles {
    Tile tiles[MAX_TILE_COUNT];
    unsigned length;
} Tiles;

void read_tiles(Tiles* tiles) {
    FILE* fp = fopen("inputs/day09.txt", "r");
    if (!fp) {
        perror("fopen");
        return;
    }

    while (tiles->length < MAX_TILE_COUNT &&
           fscanf(fp, "%ld,%ld", &tiles->tiles[tiles->length].x,
                  &tiles->tiles[tiles->length].y) == 2) {
        tiles->length++;
    }

    fclose(fp);
}

void part1(Tiles* tiles) {
    long biggest_area = 0;

    for (size_t ta_i = 0; ta_i < tiles->length; ta_i++) {
        for (size_t tb_i = ta_i + 1; tb_i < tiles->length; tb_i++) {
            Tile* tile_a = &tiles->tiles[ta_i];
            Tile* tile_b = &tiles->tiles[tb_i];
            long area = (labs(tile_a->x - tile_b->x) + 1) *
                        (labs(tile_a->y - tile_b->y) + 1);
            if (area > biggest_area) {
                biggest_area = area;
                printf("%ld,%ld*%ld,%ld = %ld\n", tile_a->x, tile_a->y,
                       tile_b->x, tile_b->y, area);
            };
        }
    }

    printf("biggest_area: %ld\n", biggest_area);
}

int main() {
    Tiles tiles;
    read_tiles(&tiles);
    part1(&tiles);
}

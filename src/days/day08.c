#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <limits.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_JUNCTION_BOX_COUNT 1000
#define CONNECTION_COUNT 1000

typedef struct JunctionBox {
    int x, y, z;
} JunctionBox;

typedef struct JunctionBoxes {
    JunctionBox boxes[MAX_JUNCTION_BOX_COUNT];
    unsigned length;
} JunctionBoxes;

typedef struct Connection {
    unsigned a, b;
    float distance;
} Connection;

int compare_connections(const void* a, const void* b) {
    Connection* x = (Connection*)a;
    Connection* y = (Connection*)b;
    return x->distance - y->distance;
}

typedef struct Circuit {
    unsigned members[MAX_JUNCTION_BOX_COUNT];
    unsigned length;
} Circuit;

int compare_circuits(const void* a, const void* b) {
    Circuit* x = (Circuit*)a;
    Circuit* y = (Circuit*)b;
    return y->length - x->length;
}

void read_junction_boxes(JunctionBoxes* junction_boxes) {
    FILE* fp = fopen("inputs/day08.txt", "r");
    if (!fp) {
        perror("fopen");
        return;
    }

    while (junction_boxes->length < MAX_JUNCTION_BOX_COUNT &&
           fscanf(fp, "%d,%d,%d",
                  &junction_boxes->boxes[junction_boxes->length].x,
                  &junction_boxes->boxes[junction_boxes->length].y,
                  &junction_boxes->boxes[junction_boxes->length].z) == 3) {
        junction_boxes->length++;
    }

    fclose(fp);
}

float get_junction_box_distance(JunctionBox* a, JunctionBox* b) {
    return sqrt(pow(a->x - b->x, 2) + pow(a->y - b->y, 2) +
                pow(a->z - b->z, 2));
}

unsigned find_circuit_with_member(Circuit* circuits, unsigned circuits_length,
                                  unsigned jb_i) {
    for (size_t c_i = 0; c_i < circuits_length; c_i++) {
        Circuit* circuit = &circuits[c_i];
        for (size_t e_i = 0; e_i < circuit->length; e_i++) {
            unsigned member = circuit->members[e_i];
            if (member == jb_i) return c_i;
        }
    }
    return UINT_MAX;
}

Connection* get_connections(JunctionBoxes* junction_boxes,
                            unsigned* connections_length) {
    Connection* connections =
        (Connection*)malloc(MAX_JUNCTION_BOX_COUNT * MAX_JUNCTION_BOX_COUNT /
                            2 * sizeof(Connection));
    *connections_length = 0;

    for (size_t a_i = 0; a_i < junction_boxes->length; a_i++) {
        JunctionBox* jb_a = &junction_boxes->boxes[a_i];

        for (size_t b_i = a_i + 1; b_i < junction_boxes->length; b_i++) {
            JunctionBox* jb_b = &junction_boxes->boxes[b_i];
            Connection* connection = &connections[*connections_length];
            connection->a = a_i;
            connection->b = b_i;
            connection->distance = get_junction_box_distance(jb_a, jb_b);
            (*connections_length)++;
        }
    }
    return connections;
}

void part1(JunctionBoxes* junction_boxes) {
    unsigned connections_length;
    Connection* connections =
        get_connections(junction_boxes, &connections_length);
    qsort(connections, connections_length, sizeof(Connection),
          compare_connections);

    Circuit circuits[MAX_JUNCTION_BOX_COUNT];
    for (size_t c_i = 0; c_i < junction_boxes->length; c_i++) {
        circuits[c_i].members[0] = c_i;
        circuits[c_i].length = 1;
    }
    unsigned circuits_length = junction_boxes->length;

    for (size_t c_i = 0; c_i < CONNECTION_COUNT; c_i++) {
        Connection* connection = &connections[c_i];

        unsigned circuit_a_i =
            find_circuit_with_member(circuits, circuits_length, connection->a);
        unsigned circuit_b_i =
            find_circuit_with_member(circuits, circuits_length, connection->b);
        if (circuit_a_i == circuit_b_i) continue;
        Circuit* circuit_a = &circuits[circuit_a_i];
        Circuit* circuit_b = &circuits[circuit_b_i];

        for (size_t m_i = 0; m_i < circuit_b->length; m_i++) {
            circuit_a->members[circuit_a->length] = circuit_b->members[m_i];
            circuit_a->length++;
        }
        circuit_b->length = 0;
    }

    qsort(circuits, circuits_length, sizeof(Circuit), compare_circuits);

    long out = 1;

    for (size_t c_i = 0; c_i < 3; c_i++) {
        Circuit* circuit = &circuits[c_i];
        out *= circuit->length;
    }

    printf("out: %ld\n", out);

    free(connections);
}

void part2(JunctionBoxes* junction_boxes) {
    long out = 0;

    unsigned connections_length;
    Connection* connections =
        get_connections(junction_boxes, &connections_length);
    qsort(connections, connections_length, sizeof(Connection),
          compare_connections);

    Circuit circuits[MAX_JUNCTION_BOX_COUNT];
    for (size_t c_i = 0; c_i < junction_boxes->length; c_i++) {
        circuits[c_i].members[0] = c_i;
        circuits[c_i].length = 1;
    }
    unsigned circuits_length = junction_boxes->length;

    for (size_t c_i = 0; true; c_i++) {
        Connection* connection = &connections[c_i];

        unsigned circuit_a_i =
            find_circuit_with_member(circuits, circuits_length, connection->a);
        unsigned circuit_b_i =
            find_circuit_with_member(circuits, circuits_length, connection->b);
        if (circuit_a_i == circuit_b_i) continue;
        Circuit* circuit_a = &circuits[circuit_a_i];
        Circuit* circuit_b = &circuits[circuit_b_i];

        for (size_t m_i = 0; m_i < circuit_b->length; m_i++) {
            circuit_a->members[circuit_a->length] = circuit_b->members[m_i];
            circuit_a->length++;
        }
        circuit_b->length = 0;

        if (circuit_a->length == junction_boxes->length) {
            out = junction_boxes->boxes[connection->a].x *
                  junction_boxes->boxes[connection->b].x;
            break;
        };
    }

    printf("out: %ld\n", out);

    free(connections);
}

int main() {
    JunctionBoxes junction_boxes;
    read_junction_boxes(&junction_boxes);
    part1(&junction_boxes);
    part2(&junction_boxes);
}

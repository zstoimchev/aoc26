#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int matrix[6][6] = {
    {6, 1, 2, 3, 4, 5},
    {5, 6, 1, 2, 3, 4},
    {4, 5, 6, 1, 2, 3},
    {3, 4, 5, 6, 1, 2},
    {2, 3, 4, 5, 6, 1},
    {1, 2, 3, 4, 5, 6}
};

short get_index(char input);

int compute(const char sWaypoint[]);

short get_rank(char input);

int compare(const void *a, const void *b);

int main(const int argc, char *argv[]) {
    const char *sInput = "practice.txt";
    if (argc == 2) sInput = argv[1];
    printf("Reading input from file: %s\n", sInput);

    FILE *fptr = fopen(sInput, "r");
    if (fptr == NULL) {
        printf("Error reading input from file %s...", sInput);
        return 1;
    }

    char *sWaypoint = nullptr;
    size_t len = 0;
    if (getline(&sWaypoint, &len, fptr) == -1) {
        free(sWaypoint);
        return 1;
    }
    fclose(fptr);

    int steps = compute(sWaypoint);
    printf("Result part A: %d steps\n", steps);

    qsort(sWaypoint, strlen(sWaypoint), sizeof(char), compare);
    steps = compute(sWaypoint);
    printf("Result part B: %d steps\n", steps);

    free(sWaypoint);
    return 0;
}

short get_index(const char input) {
    switch (input) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: return -1;
    }
}

int compute(const char sWaypoint[]) {
    int steps = 0;
    char previous = 'r';

    for (size_t i = 0; i < strlen(sWaypoint); i++) {
        const short from = get_index(previous);
        const short to = get_index(sWaypoint[i]);

        if (from == -1 || to == -1) {
            printf("Invalid waypoint character\n");
            return -1;
        }

        steps += matrix[from][to];
        previous = sWaypoint[i];
    }

    return steps;
}

short get_rank(const char input) {
    switch (input) {
        case 'r': return 6;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: return 0;
    }
}

int compare(const void *a, const void *b) {
    return get_rank(*(char *) b) - get_rank(*(char *) a);
}

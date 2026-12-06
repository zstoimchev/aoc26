#include <stdio.h>
#include <stdlib.h>
#include <string.h>

short get_index(char input);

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

    char *temp = malloc(strlen(sWaypoint) + 2);
    if (temp == NULL) {
        free(sWaypoint);
        return 1;
    }

    temp[0] = 'r';
    strcpy(temp + 1, sWaypoint);

    free(sWaypoint);
    sWaypoint = temp;

    const int matrix[6][6] = {
        {6, 1, 2, 3, 4, 5},
        {5, 6, 1, 2, 3, 4},
        {4, 5, 6, 1, 2, 3},
        {3, 4, 5, 6, 1, 2},
        {2, 3, 4, 5, 6, 1},
        {1, 2, 3, 4, 5, 6}
    };

    int steps = 0;
    for (size_t i = 0; i + 1 < strlen(sWaypoint); i++) {
        const short from = get_index(sWaypoint[i]);
        const short to = get_index(sWaypoint[i + 1]);

        if (from == -1 || to == -1) {
            printf("Invalid waypoint character\n");
            free(sWaypoint);
            fclose(fptr);
            return 1;
        }

        steps += matrix[from][to];
    }

    printf("Result: %d steps\n", steps);

    free(sWaypoint);
    fclose(fptr);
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

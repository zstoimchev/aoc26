#include <stdio.h>
#include <stdlib.h>
#include <string.h>

long long compute(char **matrix, size_t rows, size_t cols);

long long computePart2(char **matrix, size_t rows, size_t cols);

int main(const int argc, char *argv[]) {
    const char *sInput = "practice.txt";
    if (argc == 2) sInput = argv[1];
    printf("Reading input from file: %s\n", sInput);

    FILE *fptr = fopen(sInput, "r");
    if (fptr == NULL) {
        printf("Error reading input from file %s...", sInput);
        return 1;
    }

    char **matrix = nullptr, *sLine = nullptr;
    size_t len = 0, rows = 0, cols = 0, read;

    while ((read = getline(&sLine, &len, fptr)) != -1) {
        while (read > 0 && (sLine[read - 1] == '\n')) sLine[--read] = '\0';
        if (read == 0) continue;

        char **temp = realloc(matrix, (rows + 1) * sizeof(char *));
        if (temp == NULL) {
            free(sLine);
            for (size_t i = 0; i < rows; i++) free(matrix[i]);
            free(matrix);
            fclose(fptr);
            return 1;
        }

        matrix = temp;
        matrix[rows] = malloc((read + 1) * sizeof(char));

        if (matrix[rows] == NULL) {
            free(sLine);
            for (size_t i = 0; i < rows; i++) free(matrix[i]);
            free(matrix);
            fclose(fptr);
            return 1;
        }

        memcpy(matrix[rows], sLine, read + 1);
        if (rows == 0) cols = read;
        rows++;
    }

    free(sLine);
    fclose(fptr);

    const long long part_a = compute(matrix, rows, cols);
    printf("Result Part A: %lld squares\n", part_a);

    const long long part_b = computePart2(matrix, rows, cols);
    printf("Result Part B: %lld squares\n", part_b);

    for (size_t i = 0; i < rows; i++) free(matrix[i]);
    free(matrix);

    return 0;
}

long long compute(char **matrix, const size_t rows, const size_t cols) {
    long long squares = 0;

    for (size_t y1 = 0; y1 < rows; y1++) {
        for (size_t x1 = 0; x1 < cols; x1++) {
            if (matrix[y1][x1] != '#') continue;

            for (size_t y2 = y1 + 1; y2 < rows; y2++) {
                for (size_t x2 = x1 + 1; x2 < cols; x2++) {
                    if (y2 - y1 != x2 - x1) continue;

                    if (matrix[y1][x2] == '#' &&
                        matrix[y2][x1] == '#' &&
                        matrix[y2][x2] == '#') {
                        squares++;
                    }
                }
            }
        }
    }

    return squares;
}

long long computePart2(char **matrix, const size_t rows, const size_t cols) {
    long long squares = 0;

    for (size_t y1 = 0; y1 < rows; y1++) {
        for (size_t x1 = 0; x1 < cols; x1++) {
            if (matrix[y1][x1] != '#') continue;

            for (size_t y2 = y1; y2 < rows; y2++) {
                for (size_t x2 = x1 + 1; x2 < cols; x2++) {
                    if (matrix[y2][x2] != '#') continue;

                    const size_t dx = x2 - x1;
                    const size_t dy = y2 - y1;

                    if (dy > x1 || dx >= rows - y2) continue;

                    const size_t x3 = x1 - dy;
                    const size_t y3 = y1 + dx;

                    const size_t x4 = x2 - dy;
                    const size_t y4 = y2 + dx;

                    if (matrix[y3][x3] == '#' && matrix[y4][x4] == '#') squares++;
                }
            }
        }
    }

    return squares;
}

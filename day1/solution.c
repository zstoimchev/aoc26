#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int compare(const void *a, const void *b);

void update_top_three(int id, int freq, int ids[], int counts[]);

void update_bottom_three(int id, int freq, int ids[], int counts[]);

int main(const int argc, char *argv[]) {
    const char *sInput = "practice.txt";
    if (argc == 2) sInput = argv[1];
    printf("Reading input from file: %s\n", sInput);

    FILE *fptr = fopen(sInput, "r");
    if (fptr == NULL) {
        printf("Error reading input from file %s...", sInput);
        return 1;
    }

    int dLen = 100, dIndex = 0, dValue;
    int *arr = malloc(dLen * sizeof(int));
    if (arr == NULL) {
        fclose(fptr);
        return 1;
    }

    while (fscanf(fptr, "%d", &dValue) == 1) {
        if (dIndex >= dLen) {
            dLen *= 2;
            int *temp = realloc(arr, dLen * sizeof(int));
            if (temp == NULL) {
                free(arr);
                fclose(fptr);
                return 1;
            }
            arr = temp;
        }
        arr[dIndex++] = dValue;
    }

    fclose(fptr);
    qsort(arr, dIndex, sizeof(int), compare);

    int topIDs[3] = {0}, topCounts[3] = {0};
    int bottomIDs[3] = {0}, bottomCounts[3] = {INT_MAX, INT_MAX, INT_MAX};

    if (dIndex > 0) {
        int current = arr[0];
        int frequency = 1;

        for (int i = 1; i < dIndex; i++) {
            if (arr[i] == current) {
                frequency++;
            } else {
                update_top_three(current, frequency, topIDs, topCounts);
                update_bottom_three(current, frequency, bottomIDs, bottomCounts);
                current = arr[i];
                frequency = 1;
            }
        }
        update_top_three(current, frequency, topIDs, topCounts);
        update_bottom_three(current, frequency, bottomIDs, bottomCounts);
    }

    printf("\nResults for part A:\n");
    for (int i = 0; i < 3; i++) printf("%d. ID: %d with frequency: %d\n", i + 1, topIDs[i], topCounts[i]);
    const long long topResult = (long long) topIDs[0] * topIDs[1] * topIDs[2];
    printf("Answer: %lld\n", topResult);

    printf("\nResults for part B:\n");
    for (int i = 0; i < 3; i++) printf("%d. ID: %d with frequency: %d\n", i + 1, bottomIDs[i], bottomCounts[i]);
    const long long bottomResult = (long long) bottomIDs[0] * bottomIDs[1] * bottomIDs[2];
    printf("Answer: %lld\n", bottomResult);

    free(arr);
    return 0;
}

int compare(const void *a, const void *b) {
    const int x = *(const int *) a;
    const int y = *(const int *) b;
    return (x > y) - (x < y);
}

void update_top_three(const int id, const int freq, int ids[], int counts[]) {
    for (int i = 0; i < 3; i++) {
        if (freq > counts[i]) {
            for (int j = 2; j > i; j--) {
                ids[j] = ids[j - 1];
                counts[j] = counts[j - 1];
            }
            ids[i] = id;
            counts[i] = freq;
            break;
        }
    }
}

void update_bottom_three(const int id, const int freq, int ids[], int counts[]) {
    for (int i = 0; i < 3; i++) {
        if (freq < counts[i]) {
            for (int j = 2; j > i; j--) {
                ids[j] = ids[j - 1];
                counts[j] = counts[j - 1];
            }
            ids[i] = id;
            counts[i] = freq;
            break;
        }
    }
}

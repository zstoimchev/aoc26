#include <stdio.h>

int main() {
    FILE *fptr = fopen("practice.txt", "r");

    int dMax, dMid, dMin;
    int value;

/*    while (fscanf(fptr, "%d", &value) != EOF) {
        printf("--\n");
    }*/
    printf("Hello, World!");
    fclose(fptr);
    return 0;
}

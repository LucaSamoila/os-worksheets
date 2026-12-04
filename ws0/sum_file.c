#include <stdio.h>

int main(void) {
    FILE *f = fopen("foo.txt", "r");
    if (f == NULL) {
        perror("Could not open foo.txt");
        return 1;
    }

    int value;
    int sum = 0;
    while (fscanf(f, "%d", &value) == 1) {
        sum += value;
    }
    fclose(f);

    printf("Sum = %d\n", sum);
    return 0;
}
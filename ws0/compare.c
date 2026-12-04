#include <stdio.h>

int same(const int *a, const int *b, int length) {
    if (a == NULL || b == NULL) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        if (a[i] != b[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    int x[] = {1, 2, 3};
    int y[] = {1, 2, 3};
    int z[] = {1, 2, 4};

    printf("x vs y: %d (expect 1)\n", same(x, y, 3));
    printf("x vs z: %d (expect 0)\n", same(x, z, 3));
    printf("x vs z, first 2: %d (expect 1)\n", same(x, z, 2));
    printf("x vs NULL: %d (expect 0)\n", same(x, NULL, 3));
    return 0;
}
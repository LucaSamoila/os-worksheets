#include <stdio.h>
#include <stddef.h>

void swap(void *x, void *y, size_t size) {
    unsigned char *a = x;
    unsigned char *b = y;
    for (size_t i = 0; i < size; i++) {
        unsigned char tmp = a[i];
        a[i] = b[i];
        b[i] = tmp;
    }
}

int main(void) {
    int i1 = 1, i2 = 2;
    swap(&i1, &i2, sizeof(int));
    printf("ints: %d %d (expect 2 1)\n", i1, i2);

    double d1 = 1.5, d2 = 9.25;
    swap(&d1, &d2, sizeof(double));
    printf("doubles: %.2f %.2f (expect 9.25 1.50)\n", d1, d2);

    char c1 = 'a', c2 = 'z';
    swap(&c1, &c2, sizeof(char));
    printf("chars: %c %c (expect z a)\n", c1, c2);
    return 0;
}
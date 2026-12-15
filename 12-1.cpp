#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

int32_t bigrand(void) {
    uint32_t r1 = (uint32_t)(rand() & 0x7FFF);
    uint32_t r2 = (uint32_t)(rand() & 0x7FFF);
    return (int32_t)((r1 << 15) | r2);
}

int rand_(int l, int u) {
    if (u < l) return -1;
    if (u == l) return u;
    return rand() % (u - l) + l;
}

int main(void) {
    srand((unsigned int)time(NULL));

    for (int i = 0; i < 5; i++) {
        printf("bigrand %d\n", bigrand());
    }
    int l = 10;
    int u = 15;
    for (int i = 0; i < 5; i++) {
        printf("rand restrict %d\n", rand_(l,u));
    }

    return 0;
}

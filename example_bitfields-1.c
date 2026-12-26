#include <inttypes.h>
#include <stdio.h>

typedef struct {
    uint8_t x : 1;
    int8_t y : 2;
} Bitfield_struct;

int main(void) {

    Bitfield_struct bf_struct = {0};

    for (uint8_t i = 0; i < 10; i++) {
        // printf("x: %d\n", bf_struct.x++);
        printf("y: %d\n", bf_struct.y++);
    }

    printf("Size in bytes: %zu\n", sizeof(Bitfield_struct));

    return 0;
}

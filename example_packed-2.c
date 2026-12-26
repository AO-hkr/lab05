#include <stdint.h>
#include <stdio.h>

typedef struct {
    uint8_t a : 4;
    uint8_t b : 6;
    uint8_t c : 6;
} Normal_struct;

typedef struct {
    uint8_t a : 4;
    uint8_t b : 6;
    uint8_t c : 6;
} __attribute__((packed)) Packed_struct;

int main(void) {

    printf("Normal struct size (platform dependent): %zu\n", sizeof(Normal_struct));
    printf("Packed struct size:                      %zu\n", sizeof(Packed_struct));

    return 0;
}

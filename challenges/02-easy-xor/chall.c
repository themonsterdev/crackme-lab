#include <stdio.h>
#include <string.h>

/* "xor_secret" XOR 0x42 */
static const unsigned char target[] = {
    0x3a, 0x2d, 0x30, 0x1d, 0x31, 0x27, 0x21, 0x30, 0x27, 0x36
};

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <password>\n", argv[0]);
        return 1;
    }
    if (strlen(argv[1]) != sizeof(target)) {
        printf("Nope\n");
        return 1;
    }
    for (size_t i = 0; i < sizeof(target); i++) {
        if ((unsigned char)(argv[1][i] ^ 0x42) != target[i]) {
            printf("Nope\n");
            return 1;
        }
    }
    printf("OK\n");
    return 0;
}

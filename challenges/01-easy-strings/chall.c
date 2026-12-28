#include <stdio.h>
#include <string.h>

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <password>\n", argv[0]);
        return 1;
    }
    if (strcmp(argv[1], "super_secret_123") == 0) {
        printf("OK\n");
        return 0;
    }
    printf("Nope\n");
    return 1;
}

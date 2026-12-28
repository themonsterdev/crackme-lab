#include <stdio.h>
#include <string.h>

/* Le mot de passe est construit dynamiquement pour éviter un simple strings */
static void build_password(char *buf, size_t len) {
    const char *parts[] = { "gdb", "_", "master", "_", "42" };
    size_t pos = 0;
    for (size_t i = 0; i < sizeof(parts) / sizeof(parts[0]); i++) {
        size_t n = strlen(parts[i]);
        if (pos + n >= len) break;
        memcpy(buf + pos, parts[i], n);
        pos += n;
    }
    buf[pos] = '\0';
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <password>\n", argv[0]);
        return 1;
    }
    char expected[64];
    build_password(expected, sizeof(expected));

    if (strcmp(argv[1], expected) == 0) {
        printf("OK\n");
        return 0;
    }
    printf("Nope\n");
    return 1;
}

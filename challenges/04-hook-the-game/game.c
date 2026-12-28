#include <stdio.h>
#include <stdlib.h>

/* Fonction que le joueur doit hooker ou patcher */
__attribute__((noinline))
int check_score(int score) {
    return score >= 100;
}

int main(void) {
    int score = 0;

    while (score < 100) {
        if (check_score(score)) {
            printf("Bravo !\n");
            return 0;
        }
    }

    return 1;
}

# Write-up — 05 Hook The Game

## Analyse rapide

Dans `game.c`, `main()` boucle tant que `score < 100` sans jamais
incrémenter `score`, et appelle `check_score(score)` (marquée
`__attribute__((noinline))`). La condition de victoire n'est donc jamais
atteinte sans intervention externe.

## Méthode 1 : hook via `LD_PRELOAD` (Linux)

*Prérequis :* `check_score` doit être interposable dynamiquement (ex. binaire
compilé avec `-rdynamic` et appel via PLT, ou fonction issue d'une `.so`).
Sur `game.c` tel quel, un appel direct interne ne sera pas intercepté.

```c
int check_score(int score) {
    (void)score;
    return 1;
}
```

```bash
gcc -shared -fPIC -o hook.so hook.c
LD_PRELOAD=./hook.so ./bin/04-hook-the-game
```

## Méthode 2 : `DYLD_INSERT_LIBRARIES` (macOS)

Sur macOS, `DYLD_INSERT_LIBRARIES` ne nécessite pas de désactiver SIP pour
ses propres binaires (SIP protège surtout les binaires système Apple). En
revanche, l'interception reste limitée aux symboles dynamiques/interposables
(deux-level namespaces, symboles plats, etc.). En pratique, le patch ou
`ptrace`/LLDB est souvent plus direct.

## Méthode 3 : patcher le binaire

### Sur x86_64

```bash
objdump -d bin/04-hook-the-game | grep -A12 "<check_score>:"
```

Attention à la taille des instructions : remplacer un `xor eax, eax`
(2 octets, `31 c0`) par `mov eax, 1` (5 octets, `b8 01 00 00 00`) déborde
sur l'instruction suivante. En mémoire avec `gdb`, on préfère souvent
modifier le registre au retour (`set $eax = 1`) ou réécrire le prologue/ret
avec un `ret` propre si la place le permet.

### Sur ARM64 (cas du conteneur actuel)

En ARM64, les instructions font 4 octets (alignées). Pour forcer le retour
`1` dans `check_score`, on peut patcher le début de la fonction en :

- `mov w0, #1` (`0x52800020`)
- `ret` (`0xd65f03c0`)

*(Ou utiliser un traceur `ptrace` adapté à `aarch64` avec `PTRACE_GETREGSET` /
`NT_PRSTATUS` et `regs[0] = 1`.)*

## Vérification / Flag

Sortie attendue de `game.c` :

```text
Bravo !
```

Flag (si le challenge/corrigé l'associe à l'épreuve) :

```text
hook_the_game
```

## Ce que j'ai appris

- `LD_PRELOAD` et `DYLD_INSERT_LIBRARIES` ne fonctionnent que si le symbole
  passe par la liaison dynamique attendue.
- Sur x86_64, la longueur des instructions impose de vérifier l'espace
  disponible avant de patcher en place ; sur ARM64, l'encodage est fixe
  (4 octets).
- `__attribute__((noinline))` empêche l'inlining, ce qui facilite le
  repérage du symbole et le patching.

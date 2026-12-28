# 05 — Hook The Game

- **Difficulté** : Moyen
- **Catégorie** : Reverse / Hook
- **Concept** : patch binaire, `ptrace` / désassemblage (pistes `LD_PRELOAD` / `DYLD_INSERT_LIBRARIES` selon design)

## Énoncé

Le binaire `04-hook-the-game` simule une boucle de jeu qui appelle
`check_score(score)` pour vérifier la victoire. Malgré la condition
`score >= 100`, la partie ne se termine jamais sur une victoire.

Trouve pourquoi, contourne ou corrige la vérification, et fais afficher
`Bravo !` (code retour `0`).

## Indice

`check_score()` est marquée `__attribute__((noinline))`. Selon l'approche :

1. **Patcher** le binaire : modifier l'instruction de retour ou la condition.
2. **Hooker à l'exécution** : intercepter l'appel via `ptrace` (ou `LD_PRELOAD` /
   `DYLD_INSERT_LIBRARIES` si la fonction est exposée dynamiquement).

## Fichiers

- `challenges/04-hook-the-game/game.c` — code source
- `bin/04-hook-the-game` — binaire compilé (généré par `make`)
- `challenges/04-hook-the-game/flag.txt` — flag (si utilisé par le corrigé)

## Vérification

```bash
./bin/04-hook-the-game
echo "rc=$?"
```

## Write-up

Voir [le write-up](../writeups/04-hook-the-game.md).

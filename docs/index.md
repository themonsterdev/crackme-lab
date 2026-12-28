# crackme-lab

Collection de challenges **CrackMe** de difficulté progressive :
strings, XOR, strcmp, vérification en assembleur. Chaque défi contient
un binaire, un flag et un write-up.

> ⚠️ Contenu pédagogique uniquement. Aucun code offensif, aucun exploit.
> Les binaires tournent sur vos propres machines, dans un cadre légal.

## Ce que tu vas apprendre

- Lire les chaînes d'un binaire (`strings`)
- Identifier un XOR simple et l'inverser
- Utiliser `gdb` pour intercepter un `strcmp`
- Analyser une vérification écrite à la main en assembleur x86-64

## Démarrage rapide

```bash
git clone https://github.com/themonsterdev/crackme-lab.git
cd crackme-lab

# Construire l'image (compile tout dans le conteneur)
make docker-build

# Tester tous les défis
make docker-test

# Tester un défi
docker compose exec crackme bash -c "./bin/04-hard-asm-check milchdpi"

# Lancer un shell dans le conteneur (pour explorer)
docker compose exec crackme bash

# Tester le hook (défi 05)
docker compose exec crackme bash -c '\
    cd challenges/04-hook-the-game && \
    mkdir -p ../../bin ../../build && \
    gcc -O0 -o ../../bin/04-hook-the-game game.c && \
    gcc -O0 -o ../../build/ptrace_hook ptrace_hook.c && \
    cd ../../ && \
    ./build/ptrace_hook ./bin/04-hook-the-game'
```

## Progression

| # | Défi | Difficulté | Concept |
|---|------|------------|---------|
| 01 | [Easy Strings](challenges/01-easy-strings.md) | Facile | `strings` |
| 02 | [Easy XOR](challenges/02-easy-xor.md) | Facile | XOR |
| 03 | [Medium strcmp](challenges/03-medium-strcmp.md) | Moyen | `gdb`, `strcmp` |
| 04 | [Hook The Game](challenges/04-hook-the-game.md) | Moyen | Reverse / Hook |

## Licence

MIT.

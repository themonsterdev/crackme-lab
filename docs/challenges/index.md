# Challenges

Les défis sont rangés par difficulté croissante.

| # | Défi | Difficulté | Catégorie |
|---|------|------------|-----------|
| 01 | [Easy Strings](01-easy-strings.md) | Facile | Reverse |
| 02 | [Easy XOR](02-easy-xor.md) | Facile | Reverse |
| 03 | [Medium strcmp](03-medium-strcmp.md) | Moyen | Reverse |
| 04 | [Hook The Game](04-hook-the-game.md) | Moyen | Reverse / Hook |

## Parcours conseillé

- **01–03 (bases)** : prendre en main l'analyse statique, les constantes et la logique de comparaison.
- **04 (ARM64 / QEMU)** : lire de l'assembleur sans `libc`, vérifier l'ABI d'entrée et tracer l'exécution.
- **05 (hooking & patch)** : intercepter ou modifier un comportement à l'exécution (`ptrace`, patch mémoire/binaire).

## Environnement & exécution

- **Binaires natifs** : exécutables directement dans le conteneur (`./bin/...`).
- **Binaire ARM64** : lancé via `qemu-aarch64 ./bin/04-hard-asm-check <arg>`.
- **Hooking `ptrace`** : penser à `--cap-add=SYS_PTRACE` et à l'architecture cible.

## Boîte à outils

- **Statique** : `strings`, `nm`, `objdump`, désassembleur/éditeur hexadécimal.
- **Dynamique** : `gdb`, `qemu-aarch64 -d exec,nochain`, petits scripts `ptrace`.

## Règles

- Un seul flag par défi.
- Ne pas lire `flag.txt` avant d'avoir cherché.
- Les write-ups sont dans la section [Write-ups](../writeups/index.md).

# Write-ups

Solutions détaillées des défis. À lire **après** avoir cherché.

| # | Défi | Write-up |
|---|------|----------|
| 01 | Easy Strings | [01-easy-strings.md](01-easy-strings.md) |
| 02 | Easy XOR | [02-easy-xor.md](02-easy-xor.md) |
| 03 | Medium strcmp | [03-medium-strcmp.md](03-medium-strcmp.md) |
| 04 | Hook The Game | [04-hook-the-game.md](04-hook-the-game.md) |

## Comment lire ces notes

- **Essayer d'abord** : noter l'hypothèse de départ, la commande lancée et l'écart observé avant d'ouvrir la solution.
- **Comparer les pistes** : distinguer analyse statique, trace dynamique et patch binaire plutôt que de retenir une seule recette.
- **Vérifier l'environnement** : contrôler l'architecture cible (`x86_64` vs `aarch64`) et la provenance du binaire (`bin/`).

## Thèmes couverts

- **Chaînes & logique (`01`–`03`)** : constantes, opérations XOR et comparaisons.
- **Assembleur & ABI (`04`)** : lecture de `.data`/`.text`, passage d'arguments sur la pile sous QEMU.
- **Hooking & patching (`05`)** : limites de `LD_PRELOAD`/`DYLD_INSERT_LIBRARIES`, alignement des instructions et `ptrace`.

## Pièges récurrents

- **Binaire périmé** : toujours vérifier avec `make` ou `objdump` que l'exécutable correspond au source.
- **Confusion d'architecture** : opcodes, registres et appels `ptrace` changent entre `x86_64` et `aarch64`.
- **Mémoire vs disque** : un patch en session de debug ne modifie pas le fichier final sans réécriture explicite.

## Voir aussi

- Liste des énoncés : [Challenges](../challenges/index.md).
- Prérequis et conteneur : [Guide rapide](../getting-started.md) et [Environnement Docker & QEMU](../docker-qemu.md).

# Outils de reverse

## Analyse statique

- `nm` / `objdump` — inspection des symboles, sections (`.data`, `.text`) et désassemblage.
- `strings` / éditeurs hexadécimaux — repérage de constantes et patch d'octets.

## Analyse dynamique & cross-archi

- `qemu-aarch64` — exécution et traces (`-d exec,nochain`) pour ARM64.
- `gdb` / `ptrace` — points d'arrêt, lecture/écriture des registres et mémoire.

## Pièges fréquents

- **ABI d'entrée** : sous Linux ARM64 avec `-nostdlib`, `argc` et `argv` se lisent sur la pile (`[sp]`, `sp + 8`), pas dans `x0`/`x1`.
- **Tailles d'instructions** : encodage variable sur `x86_64` vs mots fixes de 4 octets sur `aarch64`.

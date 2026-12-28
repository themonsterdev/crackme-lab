# Démarrage

## Prérequis

=== "Linux"

    ```bash
    sudo apt install gcc gdb nasm binutils python3 make
    ```

=== "macOS"

    ```bash
    # Outils de base (clang, make, etc.)
    xcode-select --install

    # NASM pour le défi assembleur
    brew install nasm

    # Rosetta 2 (Apple Silicon) pour exécuter les binaires x86-64
    softwareupdate --install-rosetta
    ```

=== "Windows"

    Utilise **WSL2** (Ubuntu) et suis les instructions Linux.

    ```powershell
    wsl --install
    ```

## Cloner le dépôt

```bash
git clone https://github.com/themonsterdev/crackme-lab.git
cd crackme-lab
```

## Compiler les binaires

=== "Linux"

    ```bash
    make
    ```

=== "macOS"

    ```bash
    make
    ```

    > Le défi 04 est compilé en x86-64 et tourne via Rosetta 2 sur Apple Silicon.

=== "Windows (WSL2)"

    ```bash
    make
    ```

### Compiler un seul défi

=== "Linux"

    ```bash
    cd challenges/01-easy-strings
    gcc -O0 -o chall chall.c
    ```

=== "macOS"

    ```bash
    cd challenges/01-easy-strings
    clang -O0 -o chall chall.c
    ```

### Défi assembleur uniquement

=== "Linux"

    ```bash
    cd challenges/04-hard-asm-check
    nasm -f elf64 chall.asm -o chall.o
    ld chall.o -o chall
    ```

=== "macOS"

    ```bash
    cd challenges/04-hard-asm-check
    nasm -f macho64 chall_macos.asm -o chall.o
    clang -arch x86_64 -nostdlib -Wl,-e,_start \
          -Wl,-syslibroot,$(xcrun --show-sdk-path) -Wl,-lSystem \
          chall.o -o chall
    ```

## Lancer un défi

=== "Linux"

    ```bash
    ./bin/01-easy-strings <secret>
    ```

=== "macOS"

    ```bash
    ./bin/01-easy-strings <secret>
    ```

=== "Windows (WSL2)"

    ```bash
    ./bin/01-easy-strings <secret>
    ```

Si le mot de passe est correct, le binaire affiche `OK`.

## Test rapide (tous les défis)

```bash
make
./bin/01-easy-strings <secret>
./bin/02-easy-xor <secret>
./bin/03-medium-strcmp <secret>
./bin/04-hard-asm-check <secret>
```

Chaque commande doit afficher `OK`.

## Vérifier les flags

Chaque dossier de défi contient un `flag.txt` pour vérifier ta réponse
(ne le lis pas avant d'avoir cherché !).

## Convention

- `challenges/NN-slug/` : le binaire et sa source
- `docs/challenges/NN-slug.md` : l'énoncé
- `docs/writeups/NN-slug.md` : la solution

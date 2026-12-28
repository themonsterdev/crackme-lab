# crackme-lab

Challenges CrackMe de difficulté progressive, avec documentation MkDocs
Material.

## Documentation

La doc complète est publiée sur GitHub Pages :
https://themonsterdev.github.io/crackme-lab/

## Démarrage rapide

### Mac OS

```bash
# Compiler les challenges
make

# Tester tous les défis
make test

# Tester un défi
./bin/01-easy-strings super_secret_123
```

### Docker

```bash
# Construire l'image (compile tout dans le conteneur)
make docker-setup

# Compiler les challenges
make docker-build

# Tester tous les défis
make docker-test

# Tester un défi
docker compose exec crackme bash -c "bin/01-easy-strings super_secret_123"

# Lancer un shell dans le conteneur (pour explorer)
docker compose exec crackme bash

# Tester le hook (défi 05)
docker compose exec crackme bash -c '\
    cd challenges/04-hook-the-game && \
    mkdir -p ../../bin ../../build && \
    gcc -O0 -o ../../bin/04-hook-the-game game.c && \
    gcc -O0 -o ../../bin/ptrace_hook ptrace_hook.c && \
    cd ../../ && \
    ./bin/ptrace_hook ./bin/04-hook-the-game'
```

Chaque commande doit afficher `OK`.

> Sur macOS, le défi 04 est compilé en x86-64 et tourne via Rosetta 2.
> Sur Linux, tout tourne nativement.

## Lancer la doc en local

```bash
python3 -m pip install -r requirements.txt --break-system-packages
mkdocs serve
```

Puis ouvrir http://127.0.0.1:8000.

## Déployer sur GitHub Pages

```bash
mkdocs gh-deploy
```

## Structure

- `docs/` : documentation MkDocs
- `challenges/` : binaires et sources des défis
- `mkdocs.yml` : configuration MkDocs

## Licence

MIT.

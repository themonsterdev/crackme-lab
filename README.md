# crackme-lab

Challenges CrackMe de difficulté progressive, avec documentation MkDocs
Material.

## Documentation

La doc complète est publiée sur GitHub Pages :
https://themonsterdev.github.io/crackme-lab/

## Test rapide

```bash
make
./bin/01-easy-strings <secret>
./bin/02-easy-xor <secret>
./bin/03-medium-strcmp <secret>
./bin/04-hard-asm-check <secret>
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

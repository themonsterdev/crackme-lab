# 01 — Easy Strings

- **Difficulté** : Facile
- **Catégorie** : Reverse
- **Concept** : `strings`

## Énoncé

Le binaire `chall` demande un mot de passe. Trouve-le.

```bash
docker compose exec crackme bash -c "./bin/01-easy-strings <mot_de_passe>"
```

Si le mot de passe est correct, le binaire affiche `OK`.

## Indice

Les chaînes de caractères du binaire peuvent contenir des informations utiles.

## Fichiers

- `bin/01-easy-strings`
- `challenges/01-easy-strings/chall.c`

## Vérification

```bash
cat challenges/01-easy-strings/flag.txt
```

## Write-up

Voir [le write-up](../writeups/01-easy-strings.md).

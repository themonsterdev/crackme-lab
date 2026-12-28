# 02 — Easy XOR

- **Difficulté** : Facile
- **Catégorie** : Reverse
- **Concept** : XOR

## Énoncé

Le binaire `chall` compare ton entrée à une chaîne transformée par XOR.
Retrouve le mot de passe original.

```bash
docker compose exec crackme bash -c "./bin/02-easy-xor <mot_de_passe>"
```

## Indice

La constante `0x42` apparaît dans le code. Le XOR est son propre inverse.

## Fichiers

- `bin/02-easy-xor`
- `challenges/02-easy-xor/chall.c`

## Vérification

```bash
cat challenges/02-easy-xor/flag.txt
```

## Write-up

Voir [le write-up](../writeups/02-easy-xor.md).

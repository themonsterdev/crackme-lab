# 02 — Easy XOR

- **Difficulté** : Facile
- **Catégorie** : Reverse
- **Concept** : XOR

## Énoncé

Le binaire `chall` compare ton entrée à une chaîne transformée par XOR.
Retrouve le mot de passe original.

```bash
./chall <mot_de_passe>
```

## Indice

La constante `0x42` apparaît dans le code. Le XOR est son propre inverse.

## Fichiers

- `challenges/02-easy-xor/chall`
- `challenges/02-easy-xor/chall.c`

## Vérification

```bash
cat challenges/02-easy-xor/flag.txt
```

## Write-up

Voir [le write-up](../writeups/02-easy-xor.md).

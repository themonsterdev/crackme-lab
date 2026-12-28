# 03 — Medium strcmp

- **Difficulté** : Moyen
- **Catégorie** : Reverse
- **Concept** : `gdb`, `strcmp`

## Énoncé

Le binaire `bin/03-medium-strcmp` compare ton entrée à un mot de passe stocké en mémoire.
Retrouve-le.

```bash
./bin/03-medium-strcmp <mot_de_passe>
```

## Indice

Pose un point d'arrêt sur `strcmp` et lis le second argument (`$rsi`).

## Fichiers

- `bin/03-medium-strcmp`
- `challenges/03-medium-strcmp/chall.c`

## Vérification

```bash
cat challenges/03-medium-strcmp/flag.txt
```

## Write-up

Voir [le write-up](../writeups/03-medium-strcmp.md).

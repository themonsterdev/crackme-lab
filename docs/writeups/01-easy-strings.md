# Write-up — 01 Easy Strings

## Méthode

```bash
cd challenges/01-easy-strings
strings chall | grep -i -E 'pass|secret|flag'
```

On voit apparaître `super_secret_123`.

## Vérification

```bash
./chall super_secret_123
# OK
```

## Flag

```
super_secret_123
```

## Ce que j'ai appris

- `strings` est le premier réflexe sur un binaire.
- `grep` filtre rapidement les résultats pertinents.

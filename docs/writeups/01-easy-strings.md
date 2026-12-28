# Write-up — 01 Easy Strings

## Méthode

```bash
strings bin/01-easy-strings | grep -i -E 'pass|secret|flag'
```

On voit apparaître `super_secret_123`.

## Vérification

```bash
docker compose exec crackme bash -c "./bin/01-easy-strings super_secret_123"
# OK
```

## Flag

```
super_secret_123
```

## Ce que j'ai appris

- `strings` est le premier réflexe sur un binaire.
- `grep` filtre rapidement les résultats pertinents.

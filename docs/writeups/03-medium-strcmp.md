# Write-up — 03 Medium strcmp

## Méthode

On lance `gdb` et on pose un point d'arrêt sur `strcmp` :

```bash
gdb ./bin/03-medium-strcmp
(gdb) break strcmp
(gdb) run test
(gdb) x/s $rsi
```

`$rsi` contient le mot de passe attendu :

```
0x555555556004: "gdb_master_42"
```

## Vérification

```bash
./chall gdb_master_42
# OK
```

## Flag

```
gdb_master_42
```

## Ce que j'ai appris

- `strcmp(a, b)` : `a` est dans `rdi`, `b` dans `rsi`.
- Poser un breakpoint sur `strcmp` et lire `$rsi` est un réflexe rapide.

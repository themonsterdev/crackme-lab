# Write-up — 02 Easy XOR

## Méthode

En désassemblant `chall`, on repère une boucle qui fait :

```asm
xor al, 0x42
cmp al, [target + rcx]
```

La constante `0x42` est la clé XOR. On récupère le tableau `target` et on
lui applique le même XOR pour retrouver le mot de passe.

```python
target = bytes([0x3a, 0x28, 0x39, 0x19, 0x32, 0x3e, 0x28, 0x3e, 0x2e, 0x3f])
flag = bytes(b ^ 0x42 for b in target).decode()
print(flag)
```

Résultat :

```
xor_secret
```

## Vérification

```bash
./chall xor_secret
# OK
```

## Flag

```
xor_secret
```

## Ce que j'ai appris

- Le XOR est son propre inverse : `a ^ k ^ k = a`.
- Repérer une constante répétée dans une boucle = souvent une clé XOR.

# Write-up — 04 Hard ASM Check

## Méthode

Le binaire est écrit à la main en assembleur. On désassemble `_start` :

```bash
objdump -d -M intel chall | less
```

On repère une boucle qui compare chaque caractère de l'entrée à un tableau
`target`, après avoir soustrait `0x05` (ou appliqué un décalage).

```asm
mov al, [rsi + rcx]
sub al, 0x05
cmp al, [target + rcx]
jne .nope
```

On récupère `target` et on ajoute `0x05` à chaque octet :

```python
target = bytes([0x68, 0x64, 0x67, 0x5e, 0x63, 0x5f, 0x6b, 0x64])
flag = bytes(b + 0x05 for b in target).decode()
print(flag)
```

Résultat :

```
asm_crack
```

## Vérification

```bash
./chall asm_crack
# OK
```

## Flag

```
asm_crack
```

## Ce que j'ai appris

- Lire une boucle assembleur caractère par caractère.
- Repérer un décalage constant (`sub al, 0x05`) et l'inverser (`+ 0x05`).

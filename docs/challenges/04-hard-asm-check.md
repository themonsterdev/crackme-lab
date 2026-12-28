# 04 — Hard ASM Check

- **Difficulté** : Difficile
- **Catégorie** : Reverse / ASM
- **Concept** : analyse assembleur

## Énoncé

Le binaire `chall` est écrit à la main en assembleur x86-64. La vérification
du mot de passe se fait caractère par caractère, avec un décalage. Retrouve
le mot de passe.

```bash
./chall <mot_de_passe>
```

## Indice

Désassemble `_start` et suis la boucle de comparaison. Chaque caractère est
décalé d'une valeur constante avant comparaison.

## Fichiers

- `challenges/04-hard-asm-check/chall`
- `challenges/04-hard-asm-check/chall.asm`

## Vérification

```bash
cat challenges/04-hard-asm-check/flag.txt
```

## Write-up

Voir [le write-up](../writeups/04-hard-asm-check.md).

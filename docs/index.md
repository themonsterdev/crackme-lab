# crackme-lab

Collection de challenges **CrackMe** de difficulté progressive :
strings, XOR, strcmp, vérification en assembleur. Chaque défi contient
un binaire, un flag et un write-up.

> ⚠️ Contenu pédagogique uniquement. Aucun code offensif, aucun exploit.
> Les binaires tournent sur vos propres machines, dans un cadre légal.

## Ce que tu vas apprendre

- Lire les chaînes d'un binaire (`strings`)
- Identifier un XOR simple et l'inverser
- Utiliser `gdb` pour intercepter un `strcmp`
- Analyser une vérification écrite à la main en assembleur x86-64

## Démarrage rapide

```bash
git clone https://github.com/themonsterdev/crackme-lab.git
cd crackme-lab
cd challenges/01-easy-strings
./chall test
```

## Progression

| # | Défi | Difficulté | Concept |
|---|------|------------|---------|
| 01 | [Easy Strings](challenges/01-easy-strings.md) | Facile | `strings` |
| 02 | [Easy XOR](challenges/02-easy-xor.md) | Facile | XOR |
| 03 | [Medium strcmp](challenges/03-medium-strcmp.md) | Moyen | `gdb`, `strcmp` |
| 04 | [Hard ASM Check](challenges/04-hard-asm-check.md) | Difficile | Assembleur |

## Licence

MIT.

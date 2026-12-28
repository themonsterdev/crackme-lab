# Architecture du lab

## Vue d'ensemble

`crackme-lab` est un environnement d'entraînement au reverse engineering et au hooking, composé de sources C/ASM, d'un `Makefile` de build et de binaires générés dans `bin/`.

## Organisation des dossiers

- `challenges/` — codes sources des épreuves (`01` à `05`) et fichiers associés.
- `bin/` — exécutables compilés (natifs et cross-compilés ARM64).
- `build/` — artefacts intermédiaires et outils auxiliaires (ex. `ptrace_hook`).
- `docs/` — documentation MkDocs Material et write-ups.

## Progression des épreuves

- **01–03** : chaînes, XOR, comparaisons standards.
- **04** : vérification en assembleur ARM64 (`-nostdlib`, exécution via QEMU).
- **05** : contournement / hooking d'une fonction (`check_score`).

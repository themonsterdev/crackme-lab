#!/usr/bin/env bash
set -euo pipefail

echo "=== Vérification des challenges ==="
for dir in challenges/*/; do
    name=$(basename "$dir")
    if [[ -f "$dir/flag.txt" ]]; then
        flag=$(cat "$dir/flag.txt")
        echo "[$name] flag: $flag"
    fi
done
echo "=== Terminé ==="

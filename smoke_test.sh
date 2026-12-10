#!/usr/bin/env bash
# Run from project root after compiling both executables.
set -euo pipefail
[[ -x ./p3 && -x ./signature_compare ]] || { echo 'Build both executables first.' >&2; exit 1; }
for id in 0 5 7 17; do
  ./p3 "$id" > /dev/null
done
for id in 0 11 12 13 14 15 16 17 18; do
  ./signature_compare "$id" 0 > /dev/null
done
./signature_compare 17 0.20 > /dev/null
echo 'PASS: p3 and signature_compare smoke tests.'

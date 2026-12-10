#!/usr/bin/env bash
# Run the existing single-lambda signature_compare executable at a fixed set of
# permissible lambda values. Run this from the Project4 directory after building.
# Usage: bash run_lambda_sweep.sh [output-directory]
set -euo pipefail

if [[ ! -x ./signature_compare ]]; then
    echo 'Error: ./signature_compare not found. Run make -f signature.mk signature_compare first.' >&2
    exit 1
fi

output_dir="${1:-signature_results}"
mkdir -p "$output_dir"
combined="$output_dir/all_lambda_results.csv"
: > "$combined"
first=1

run_case() {
    local test_id="$1"
    shift
    local case_prefix
    printf -v case_prefix 'p%02d' "$test_id"
    local lambda output
    for lambda in "$@"; do
        output="$output_dir/${case_prefix}_lambda_${lambda}.csv"
        ./signature_compare "$test_id" "$lambda" \
            "signature_data/${case_prefix}_xy.txt" "$output"
        if (( first )); then
            head -n 1 "$output" >> "$combined"
            first=0
        fi
        tail -n +2 "$output" >> "$combined"
    done
}

# Each schedule respects the current positivity requirement for adjusted values.
# Shared lambda values enable comparisons; extended ranges test sensitivity.
run_case 11 0 0.01 0.02 0.03 0.04 0.08 0.15 0.19
run_case 12 0 0.005 0.01 0.02 0.03 0.04 0.06
run_case 13 0 0.005 0.01 0.02 0.03 0.04
run_case 14 0 0.005 0.01 0.02 0.03 0.04
run_case 15 0 0.005 0.01 0.02 0.03 0.04
run_case 16 0 0.05 0.10 0.15 0.20 0.25 0.28
run_case 17 0 0.05 0.10 0.15 0.20 0.25 0.28

echo "Completed all sweeps. Combined CSV: $combined"

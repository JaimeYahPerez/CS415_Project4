#!/usr/bin/env bash
set -euo pipefail
for case_id in 18 19 20 21 22; do
  for suffix in c w v; do
    test -f "KnapsackTestData/p${case_id}_${suffix}.txt" || {
      echo "Missing p${case_id}_${suffix}.txt: restore p19-p22 before museum sweep" >&2
      exit 1
    }
  done
  test -f "signature_data/p${case_id}_xy.txt" || {
    echo "Missing p${case_id}_xy.txt: restore p19-p22 before museum sweep" >&2
    exit 1
  }
done
mkdir -p museum_signature_results
printf 'case,lambda,mode,algorithm,capacity,raw_value,adjusted_objective_exact,adjusted_objective_integer,selected_weight,selected_count,sum_origin_distances,basic_ops,space_taken,selected_indices\n' > museum_signature_results/all_museum_results.csv
for case_id in 18 19 20 21 22; do
  for lambda in 0 0.25 0.50 0.75 1.00 1.25; do
    result_file="museum_signature_results/p${case_id}_lambda_${lambda}.csv"
    ./signature_compare "$case_id" "$lambda" "signature_data/p${case_id}_xy.txt" "$result_file"
    tail -n +2 "$result_file" >> museum_signature_results/all_museum_results.csv
  done
done
printf 'Created museum_signature_results/all_museum_results.csv\n'

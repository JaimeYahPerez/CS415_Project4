# Distance-penalty signature conversion (revised Project 4)

## Replace/add in your Project4 folder

Add `distance_penalty.hpp` and `distance_penalty.cpp`.
Replace `signature_compare.cpp` and `signature.mk`.
In `knapsack.cpp`, remove the old debug print `printf("stored states: %d\\n", storedStates);` (a copy with only this edit is provided). Coordinate this small change with your partner.

Do NOT replace `knapsack.hpp`, `input.cpp`, `greedy_sort.cpp`, `greedy_heap.cpp`, or the input and coordinate files. Their interfaces are reused.

## Build and run

    make -f signature.mk clean_signature
    make -f signature.mk signature_compare
    ./signature_compare 17 0
    ./signature_compare 17 0.20
    ./signature_compare 17 0.20 signature_data/p17_xy.txt signature_p17_lambda020.csv
    ./signature_compare 12 0.02 signature_data/p12_xy.txt signature_p12_lambda002.csv

The CSV contains ten rows per run: five algorithms on original item values and the same five on distance-penalized item values.

## Exact objective and numerical implementation

For each item, calculate its distance to fixed origin (0,0):

    D_i = hypot(x_i, y_i)
    V'_i = V_i - lambda * D_i

Original knapsack algorithms store `Item.value` in an integer (`long long`), so `V'_i` is rounded once to the nearest integer before the algorithms run. The CSV records both the exact (double) adjusted objective of each selected subset and the integer objective used by the algorithms.

For this first version, the program rejects lambda choices producing values that round to zero or below. This avoids changing the behavior of the required greedy algorithms; select smaller lambda values for these experiments. A future signature-only variant can explicitly handle nonpositive values.

No item-to-item distance or visiting order is computed in the signature comparison; `loot_route.cpp` is linked only to reuse `readLootPositions()`.

## Suggested cases

p11: lambda 0, 0.01, 0.02, 0.03
p12: lambda 0, 0.01, 0.02, 0.03
p13–p15: lambda 0, 0.01, 0.02, 0.03
p16–p17: lambda 0, 0.1, 0.2, 0.28

Use the same lambda across algorithms and compare original versus penalized selections on the same case. p11/p12 share the same weights and values, providing a useful comparison of different item distances.

## Interpretation

- `raw_value` is the value of the selected items under the ORIGINAL item values.
- `adjusted_objective_exact` = raw value - lambda * sum of selected items' origin distances.
- `adjusted_objective_integer` is the sum of individually rounded penalized item values.
- `sum_origin_distances` is NOT a route length.
- `basic_ops` uses each original algorithm's counter definitions; do not interpret counts across different algorithms as wall-clock time.
- `space_taken` inherits each algorithm's existing metric; it is not necessarily allocated bytes.

The regular `main.cpp` in the uploaded ZIP still has some required outputs commented out; restore those separately for final grading. The patched signature executable is independent of the regular `p3` output.

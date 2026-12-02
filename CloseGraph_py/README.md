# Exact-repair Shannon inequality generator

[中文使用说明](使用说明.md)

Complete paired examples for n = 3 and n = 4 are included in `out_n3_both/` and `out_n4_both/`.

This program generates the irredundant inequalities for the paper's two models. System 3 retains the stored variables and repair messages. System 3-M uses repair messages only. Each system keeps its entropy coordinates indexed by labeled closed sets.

## Requirements and commands

Use Python 3.8 or later. No third-party packages are required.

```sh
python main.py 4                               # System 3, in out_n4 next to main.py
python main.py 4 results --system full          # System 3 only
python main.py 4 results_m --system message     # System 3-M only
python main.py 4 results_both --system both     # Both systems
python main.py --system message                 # Prompt for n, then generate System 3-M
```

In joint mode, look for System 3 in `results_both/system_3/` and System 3-M in `results_both/system_3_M/`. A single-system run writes directly to its output directory. Default directories for `message` and `both` are `out_n<n>_message` and `out_n<n>_both`. The accepted node count is `n >= 2`.

## How the systems are generated

The program enumerates off-diagonal message sets. A message set is closed when each complete incoming column implies a complete outgoing row at the same node. For each such set, a diagonal is required if the incoming column is complete, optional if only the outgoing row is complete, and forbidden if the outgoing row is incomplete. Adding the required diagonals and any subset of the optional ones enumerates exactly the closed sets of the full model.

The program finds each cover from a singleton or an isolated directed cycle in the off-diagonal complement. For System 3-M, a missing message forms a singleton cover unless it is its target node's only missing incoming message and that node still has a missing outgoing message. For System 3, a missing diagonal forms a singleton cover exactly when its outgoing row is complete. A missing message forms a singleton cover unless it is its target node's only missing incoming message and the target diagonal is absent. Each isolated cycle yields one cover, with its incident diagonals included in System 3. A base with one cover gives a monotonicity row. A base with two or more covers gives one inequality per unordered pair, with the join obtained by closure.

The first pass indexes the coordinates. The second pass streams the rows to CSV. A joint run reuses the off-diagonal enumeration and cycle detection across both models, and a message-only run skips all diagonal lifts. The iteration examines up to 2^(n(n−1)) message subsets and writes every requested inequality, so output size grows rapidly with n.

## Files

| File | Contents |
|---|---|
| `variables.csv` | `variable_id,bitmask,members` for the closed sets |
| `constraints_single.csv` | `constraint_id,A_id,B_id` for H(B) − H(A) ≥ 0 |
| `constraints_pair.csv` | `constraint_id,A_id,B_id,C_id,D_id` for H(B) + H(C) − H(A) − H(D) ≥ 0, where D is the closure of B ∪ C |
| `ineq_system_meta.json` | System name, counts, normalization, and file and column descriptions |
| `summary.txt` | System name, counts, elapsed time, and output location |

Entry `(i,j)` uses zero-based bit position `(i-1)*n+(j-1)` in both outputs. In System 3, diagonal entries represent stored variables. All diagonal bits are zero in System 3-M. Each output has its own variable IDs. ID 0 denotes the empty set, whose entropy is fixed at zero. The metadata field `num_variables` includes ID 0 and `num_free_coordinates` excludes it. Use the bitmask or `members` when comparing coordinates across versions or models.

```python
from insep_to_csv import read_system, to_coo

meta, rows = read_system("results_both/system_3_M")
row_indices, column_indices, values = to_coo(rows)
```

Each decoded row is a dictionary of variable IDs and coefficients. A sparse matrix built from these triplets has shape `(len(rows), meta["num_variables"])`. Use the normalization in the metadata to fix the empty-set column to zero.

## Verification

Run `python test_generator.py` to compare every generated row with a direct closure and cover calculation for n = 2, 3, and 4. The check also compares standalone and joint output files.

| n | System 3 free coordinates | System 3 inequalities | System 3-M free coordinates | System 3-M inequalities |
|---:|---:|---:|---:|---:|
| 2 | 1 | 1 | 1 | 1 |
| 3 | 39 | 89 | 30 | 74 |
| 4 | 3,361 | 40,391 | 2,515 | 33,065 |

At n = 5, direct cover enumeration gives 39,000,979 System 3 rows and 32,949,989 System 3-M rows. These counts were checked without writing the n = 5 CSV files. Start with n = 3 or 4 for a small working example.

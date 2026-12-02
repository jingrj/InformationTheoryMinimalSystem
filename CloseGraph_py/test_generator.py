"""Validate all rows for both models at n=2, 3, and 4 with direct Horn closure."""

import csv
from itertools import combinations
from pathlib import Path
from tempfile import TemporaryDirectory

from insep_to_csv import SYSTEM_DIRS, read_system, write_csv_system, write_csv_systems


EXPECTED = {
    2: {"full": (2, 1), "message": (2, 1)},
    3: {"full": (40, 89), "message": (31, 74)},
    4: {"full": (3362, 40391), "message": (2516, 33065)},
}


def oracle(n, mode):
    """Enumerate closed sets and find covers by comparing singleton closures."""
    entry = {(i, j): 1 << (i * n + j) for i in range(n) for j in range(n)}
    rules, ground = [], []
    for i in range(n):
        incoming = sum(entry[j, i] for j in range(n) if j != i)
        outgoing = sum(entry[i, j] for j in range(n) if j != i)
        ground.extend(entry[i, j] for j in range(n) if j != i)
        if mode == "full":
            ground.append(entry[i, i])
            rules.extend(((incoming, entry[i, i]), (entry[i, i], outgoing)))
        else:
            rules.append((incoming, outgoing))

    def close(mask):
        before = None
        while before != mask:
            before = mask
            for premise, new in rules:
                if mask & premise == premise:
                    mask |= new
        return mask

    subsets = [0]
    for bit in ground:
        subsets += [mask | bit for mask in subsets]
    closed = {base for base in subsets if close(base) == base}
    rows = set()
    for base in closed:
        candidates = {close(base | bit) for bit in ground if not base & bit}
        covers = sorted(
            target for target in candidates
            if not any(other != target and other & target == other for other in candidates)
        )
        if len(covers) == 1:
            rows.add((base, covers[0]))
        for left, right in combinations(covers, 2):
            rows.add((base, left, right, close(left | right)))
    return closed, rows


def read_masks(directory):
    """Decode the CSV using bitmasks so the comparison is independent of ID order."""
    with (directory / "variables.csv").open(newline="", encoding="utf-8") as stream:
        masks = {int(row["variable_id"]): int(row["bitmask"]) for row in csv.DictReader(stream)}
    rows = set()
    constraint_ids = []
    for filename in ("constraints_single.csv", "constraints_pair.csv"):
        with (directory / filename).open(newline="", encoding="utf-8") as stream:
            for row in csv.DictReader(stream):
                constraint_ids.append(int(row["constraint_id"]))
                base, left = masks[int(row["A_id"])], masks[int(row["B_id"])]
                if "C_id" in row:
                    right, join = masks[int(row["C_id"])], masks[int(row["D_id"])]
                    rows.add((base, min(left, right), max(left, right), join))
                else:
                    rows.add((base, left))
    assert masks[0] == 0
    assert len(masks) == len(set(masks.values()))
    assert len(constraint_ids) == len(rows)
    assert sorted(constraint_ids) == list(range(len(rows)))
    return set(masks.values()), rows


def main():
    with TemporaryDirectory() as temporary:
        output = Path(temporary)
        for n, expected in EXPECTED.items():
            joint = output / f"n{n}_joint"
            all_metadata = write_csv_systems(n, joint, verbose=False)
            for mode, (num_closed, num_rows) in expected.items():
                directory = joint / SYSTEM_DIRS[mode]
                standalone = output / f"n{n}_{mode}"
                meta = write_csv_system(n, standalone, verbose=False, system=mode)
                assert meta == all_metadata[mode]
                assert (meta["num_variables"], meta["num_constraints_total"]) == (num_closed, num_rows)
                assert meta["num_free_coordinates"] == num_closed - 1
                assert read_masks(directory) == oracle(n, mode)
                for filename in meta["files"].values():
                    assert (directory / filename).read_bytes() == (standalone / filename).read_bytes()
                metadata, sparse_rows = read_system(directory)
                assert metadata == meta
                assert len(sparse_rows) == num_rows
            print(f"n={n}: both modes match direct closure and standalone outputs")


if __name__ == "__main__":
    main()

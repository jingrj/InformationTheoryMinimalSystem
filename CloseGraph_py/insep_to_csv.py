"""Generate the irredundant Shannon systems for the two exact-repair models."""

import csv
import json
from contextlib import ExitStack
from functools import lru_cache
from itertools import combinations
from pathlib import Path
from tempfile import TemporaryDirectory
from time import perf_counter


SYSTEM_NAMES = {"full": "System 3", "message": "System 3-M"}
SYSTEM_DIRS = {"full": "system_3", "message": "system_3_M"}


def precompute(n):
    """Use bit (i-1)*n+j-1 for entry (i,j) in either model."""
    if n < 2:
        raise ValueError("n must be an integer at least 2")
    diag_bit = [1 << (i * n + i) for i in range(n)]
    row_full = [((1 << n) - 1) << (i * n) for i in range(n)]
    full_mask = (1 << (n * n)) - 1
    return {
        "n": n,
        "diag_bit": diag_bit,
        "diag_mask": sum(diag_bit),
        "row_full": row_full,
        "row_nd": [row ^ diag for row, diag in zip(row_full, diag_bit)],
        "col_nd": [sum(1 << (i * n + j) for i in range(n) if i != j) for j in range(n)],
        "full_mask": full_mask,
        "message_mask": full_mask ^ sum(diag_bit),
    }


def bits(mask):
    while mask:
        bit = mask & -mask
        yield bit
        mask ^= bit


def submasks(mask):
    """List all submasks in increasing order, including zero."""
    submask = 0
    while True:
        yield submask
        if submask == mask:
            return
        submask = (submask - mask) & mask


def mask_to_members(mask, n):
    positions = (bit.bit_length() - 1 for bit in bits(mask))
    return ";".join(f"({pos // n + 1},{pos % n + 1})" for pos in positions)


def _closed_message_sets(P):
    for base in submasks(P["message_mask"]):
        missing = P["message_mask"] ^ base
        outgoing = tuple(missing & row for row in P["row_nd"])
        incoming = tuple(missing & col for col in P["col_nd"])
        # Each complete incoming column forces its outgoing row.
        if all(inc or not out for out, inc in zip(outgoing, incoming)):
            yield base, missing, outgoing, incoming


def _diagonal_masks(outgoing, incoming, P):
    mandatory = optional = 0
    for diag, out, inc in zip(P["diag_bit"], outgoing, incoming):
        if not inc:
            mandatory |= diag
        elif not out:
            optional |= diag
    return mandatory, optional


def _isolated_cycles(outgoing, incoming, P):
    """List (off-diagonal arc mask, incident diagonal mask) for isolated cycles."""
    n = P["n"]
    successors = {
        i: (out.bit_length() - 1) % n
        for i, (out, inc) in enumerate(zip(outgoing, incoming))
        if out and inc and not (out & (out - 1)) and not (inc & (inc - 1))
    }
    cycles = []
    while successors:
        start = next(iter(successors))
        node = start
        arcs = diagonals = 0
        while node in successors:
            arcs |= outgoing[node]
            diagonals |= P["diag_bit"][node]
            node = successors.pop(node)
        # Every eligible vertex has global indegree one, so no path can enter a cycle.
        if node == start:
            cycles.append((arcs, diagonals))
    return cycles


def _cover_sets(P, modes):
    """Yield (mode, base, covers), sharing the missing graph across all lifts."""
    for base, missing, outgoing, incoming in _closed_message_sets(P):
        cycles = _isolated_cycles(outgoing, incoming, P)
        critical = [
            (diag, inc, out)
            for diag, inc, out in zip(P["diag_bit"], incoming, outgoing)
            if inc and not (inc & (inc - 1))
        ]
        if "message" in modes:
            singleton_arcs = missing ^ sum(inc for _, inc, out in critical if out)
            covers = [base | bit for bit in bits(singleton_arcs)]
            covers.extend(base | arcs for arcs, _ in cycles)
            yield "message", base, covers
        if "full" in modes:
            mandatory, optional = _diagonal_masks(outgoing, incoming, P)
            full_base = base | mandatory
            for chosen in submasks(optional):
                lift = full_base | chosen
                singleton_arcs = missing ^ sum(inc for diag, inc, _ in critical if not lift & diag)
                singleton_entries = singleton_arcs | (optional ^ chosen)
                covers = [lift | bit for bit in bits(singleton_entries)]
                covers.extend(lift | arcs | diagonals for arcs, diagonals in cycles)
                yield "full", lift, covers


def _close_messages(mask, P):
    while True:
        new = mask
        for row, col in zip(P["row_nd"], P["col_nd"]):
            if mask & col == col:
                new |= row
        if new == mask:
            return mask
        mask = new


def _forced_diagonals(mask, P):
    return sum(diag for diag, col in zip(P["diag_bit"], P["col_nd"]) if mask & col == col)


def closure(mask, P, system="full"):
    """Compute the closure of an arbitrary subset for the specified model."""
    if system == "message":
        if mask & ~P["message_mask"]:
            raise ValueError("a message set can contain only off-diagonal entries")
        return _close_messages(mask, P)
    if system != "full" or mask & ~P["full_mask"]:
        raise ValueError("invalid closure system or entry mask")
    diagonals = mask & P["diag_mask"]
    messages = mask & P["message_mask"]
    for diag, row in zip(P["diag_bit"], P["row_nd"]):
        if diagonals & diag:
            messages |= row
    messages = _close_messages(messages, P)
    return messages | diagonals | _forced_diagonals(messages, P)


def _indices(P, modes):
    indices = {mode: {} for mode in modes}
    for base, _, outgoing, incoming in _closed_message_sets(P):
        if "message" in modes:
            index = indices["message"]
            index[base] = len(index)
        if "full" in modes:
            index = indices["full"]
            mandatory, optional = _diagonal_masks(outgoing, incoming, P)
            for chosen in submasks(optional):
                index[base | mandatory | chosen] = len(index)
    return indices


def build_system(n, verbose=True, system="full"):
    """Return (mask data, masks by ID, IDs by mask, cover IDs by parent ID)."""
    if system not in SYSTEM_NAMES:
        raise ValueError("build_system expects the full or message model")
    P = precompute(n)
    index = _indices(P, (system,))[system]
    children = [[] for _ in index]
    for _, base, covers in _cover_sets(P, (system,)):
        children[index[base]] = [index[cover] for cover in covers]
    if verbose:
        print(f"  {len(index):,} closed sets in {SYSTEM_NAMES[system]}", flush=True)
    return P, list(index), index, children


def _write_variables(path, index, n):
    with path.open("w", newline="", encoding="utf-8") as stream:
        writer = csv.writer(stream)
        writer.writerow(["variable_id", "bitmask", "members"])
        for mask, variable_id in index.items():
            writer.writerow([variable_id, mask, mask_to_members(mask, n)])


def _constraint_writers(stack, directory):
    streams = [
        stack.enter_context((directory / name).open("w", newline="", encoding="utf-8"))
        for name in ("constraints_single.csv", "constraints_pair.csv")
    ]
    single, pair = map(csv.writer, streams)
    single.writerow(["constraint_id", "A_id", "B_id"])
    pair.writerow(["constraint_id", "A_id", "B_id", "C_id", "D_id"])
    return single, pair


def _write_constraints(P, modes, indices, writers, verbose):
    singles = dict.fromkeys(modes, 0)
    pairs = dict.fromkeys(modes, 0)

    @lru_cache(maxsize=100_000)
    def close_projected_union(projected):
        messages = _close_messages(projected, P)
        return messages, _forced_diagonals(messages, P) if "full" in modes else 0

    for mode, base, covers in _cover_sets(P, modes):
        index = indices[mode]
        base_id = index[base]
        single, pair = writers[mode]
        constraint_id = singles[mode] + pairs[mode]
        if len(covers) == 1:
            single.writerow((constraint_id, base_id, index[covers[0]]))
            singles[mode] += 1
        else:
            for left, right in combinations(covers, 2):
                union = left | right
                messages, forced = close_projected_union(union & P["message_mask"])
                # Both covers are closed, so any diagonal already in their union has its row.
                join = messages | forced | (union & P["diag_mask"]) if mode == "full" else messages
                pair.writerow((constraint_id, base_id, index[left], index[right], index[join]))
                constraint_id += 1
            pairs[mode] = constraint_id - singles[mode]
        if verbose and (base_id + 1) % 10_000 == 0:
            total = singles[mode] + pairs[mode]
            print(f"  {SYSTEM_NAMES[mode]}: {base_id+1:,}/{len(index):,} closed sets "
                  f"and {total:,} rows", flush=True)
    return singles, pairs


def _metadata(n, mode, num_variables, single_count, pair_count):
    return {
        "n": n,
        "system": SYSTEM_NAMES[mode],
        "num_variables": num_variables,
        "num_free_coordinates": num_variables - 1,
        "fixed_variable_id": 0,
        "fixed_variable_value": 0,
        "num_constraints_single": single_count,
        "num_constraints_pair": pair_count,
        "num_constraints_total": single_count + pair_count,
        "sense": ">=",
        "rhs": 0,
        "coefficients": "+1 / -1",
        "files": {
            "variables": "variables.csv",
            "constraints_single": "constraints_single.csv",
            "constraints_pair": "constraints_pair.csv",
        },
        "column_meaning": {
            "constraints_single": "H_B - H_A >= 0",
            "constraints_pair": "H_B + H_C - H_A - H_D >= 0, D = cl(B union C)",
        },
    }


def _publish(staging, staged, destinations, metadata):
    lock = Path(staging).parent / ".closegraph-publishing"
    lock.mkdir()  # Do not interleave replacements with another writer.
    try:
        outputs = []
        for mode, directory in staged.items():
            destination = destinations[mode]
            destination.mkdir(parents=True, exist_ok=True)
            for name in (*metadata[mode]["files"].values(), "summary.txt", "ineq_system_meta.json"):
                target = destination / name
                if target.is_dir() and not target.is_symlink():
                    raise IsADirectoryError(f"Cannot replace a directory: {target}")
                outputs.append((directory / name, target))
        backups = []
        try:
            for i, (source, target) in enumerate(outputs):
                if target.exists() or target.is_symlink():
                    backup = Path(staging) / f"backup_{i}"
                    target.replace(backup)
                    backups.append((backup, target))
                source.replace(target)
        except OSError:
            for source, target in outputs:
                if not source.exists():
                    target.replace(source)
            for backup, target in backups:
                backup.replace(target)
            raise
    finally:
        lock.rmdir()


def write_csv_systems(n, outdir, system="both", verbose=True):
    """Generate the requested systems and return metadata keyed by model."""
    if system not in (*SYSTEM_NAMES, "both"):
        raise ValueError("system must be full, message or both")
    modes = tuple(SYSTEM_NAMES) if system == "both" else (system,)
    P = precompute(n)
    started = perf_counter()
    indices = _indices(P, modes)
    outdir = Path(outdir)
    outdir.mkdir(parents=True, exist_ok=True)
    destinations = {
        mode: outdir / SYSTEM_DIRS[mode] if system == "both" else outdir
        for mode in modes
    }
    metadata = {}
    # Stage output files first so a failed generation leaves an earlier run intact.
    with TemporaryDirectory(prefix=".closegraph-", dir=outdir) as staging:
        staged = {mode: Path(staging) / mode for mode in modes}
        with ExitStack() as stack:
            writers = {}
            for mode, directory in staged.items():
                directory.mkdir()
                _write_variables(directory / "variables.csv", indices[mode], n)
                writers[mode] = _constraint_writers(stack, directory)
                if verbose:
                    closed_count = len(indices[mode])
                    print(f"  {closed_count:,} closed sets in {SYSTEM_NAMES[mode]}", flush=True)
            singles, pairs = _write_constraints(P, modes, indices, writers, verbose)
        for mode, directory in staged.items():
            meta = _metadata(n, mode, len(indices[mode]), singles[mode], pairs[mode])
            metadata[mode] = meta
            destination = destinations[mode]
            summary = (
                f"{meta['system']} for n = {n}\n"
                f"Closed sets including the empty set = {meta['num_variables']}\n"
                f"Free entropy coordinates = {meta['num_free_coordinates']}\n"
                f"Single-cover inequalities = {singles[mode]}\n"
                f"Cover-pair inequalities = {pairs[mode]}\n"
                f"Total inequalities = {meta['num_constraints_total']}\n"
                f"Sense = {meta['sense']}, right-hand side = {meta['rhs']}\n"
                f"Output directory = {destination.resolve()}\n"
                f"Elapsed time = {perf_counter() - started:.2f} seconds\n"
            )
            (directory / "summary.txt").write_text(summary, encoding="utf-8")
            (directory / "ineq_system_meta.json").write_text(
                json.dumps(meta, indent=2) + "\n", encoding="utf-8"
            )
        _publish(staging, staged, destinations, metadata)
    return metadata


def write_csv_system(n, outdir, verbose=True, system="full"):
    """Generate a single model. By default, use the original full model."""
    if system not in SYSTEM_NAMES:
        raise ValueError("write_csv_system expects the full or message model")
    return write_csv_systems(n, outdir, system=system, verbose=verbose)[system]


def read_system(outdir):
    """Return (metadata, sparse rows), with each row keyed by variable ID."""
    directory = Path(outdir)
    with (directory / "ineq_system_meta.json").open(encoding="utf-8") as stream:
        meta = json.load(stream)
    rows = []
    with (directory / "constraints_single.csv").open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream):
            rows.append({int(row["A_id"]): -1, int(row["B_id"]): 1})
    with (directory / "constraints_pair.csv").open(newline="", encoding="utf-8") as stream:
        for row in csv.DictReader(stream):
            rows.append({
                int(row["A_id"]): -1, int(row["D_id"]): -1,
                int(row["B_id"]): 1, int(row["C_id"]): 1,
            })
    return meta, rows


def to_coo(rows):
    """Convert sparse rows to (row indices, column indices, values)."""
    row_indices, column_indices, values = [], [], []
    for row_id, terms in enumerate(rows):
        for column_id, coefficient in terms.items():
            row_indices.append(row_id)
            column_indices.append(column_id)
            values.append(coefficient)
    return row_indices, column_indices, values

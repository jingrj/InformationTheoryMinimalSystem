"""Command-line entry point for the exact-repair inequality generator."""

import argparse
from pathlib import Path

from insep_to_csv import SYSTEM_DIRS, SYSTEM_NAMES, write_csv_systems


def main():
    parser = argparse.ArgumentParser(
        description="Generate System 3, System 3-M, or both as sparse CSV files."
    )
    parser.add_argument("n", nargs="?", type=int, help="number of storage nodes (at least 2)")
    parser.add_argument("outdir", nargs="?", type=Path, help="directory for the generated files")
    parser.add_argument(
        "--system", choices=(*SYSTEM_NAMES, "both"), default="full",
        help="full = System 3 (default), message = System 3-M, both = generate both",
    )
    args = parser.parse_intermixed_args()
    n = args.n
    if n is None:
        try:
            n = int(input("Enter n (an integer at least 2): "))
        except (ValueError, EOFError):
            parser.error("n must be an integer at least 2")
    if n < 2:
        parser.error("n must be an integer at least 2")
    suffix = "" if args.system == "full" else f"_{args.system}"
    outdir = args.outdir or Path(__file__).resolve().parent / f"out_n{n}{suffix}"

    print(f"Generating {args.system} output for n={n} in {outdir.resolve()}", flush=True)
    try:
        metadata = write_csv_systems(n, outdir, system=args.system)
    except OSError as error:
        parser.exit(1, f"{parser.prog}: {error}\n")
    for mode, meta in metadata.items():
        destination = outdir / SYSTEM_DIRS[mode] if args.system == "both" else outdir
        print(f"{SYSTEM_NAMES[mode]}: {meta['num_constraints_total']:,} inequalities "
              f"on {meta['num_free_coordinates']:,} free coordinates. "
              f"Saved in {destination.resolve()}")


if __name__ == "__main__":
    main()

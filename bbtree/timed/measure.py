"""Measure internal operation times on the same prepared one-map workload."""
import argparse
import csv
import json
import os
from pathlib import Path
import statistics
import struct
import subprocess
import tempfile

MASK = (1 << 64) - 1
OPERATIONS = (
    "random_insert", "sequential_insert",
    "get_hit", "get_miss", "iterate",
)
SYSTEMS = ("Lang", "Blood", "Rust BBTree-unsync")


def words(path):
    return (row[0] for row in struct.iter_unpack("<Q", path.read_bytes()))


def bindings(path):
    return dict(struct.iter_unpack("<QQ", path.read_bytes()))


def workload(data):
    random_insert = data / "random-insert.bin"
    sequential = data / "sequential-insert.bin"
    rows = bindings(random_insert)
    total = sum(rows.values()) & MASK
    count = len(rows)
    assert count and rows == bindings(sequential)
    all_keys = data / "observe-all.bin"
    observed = list(words(all_keys))
    assert len(observed) == count and set(observed) == rows.keys()
    hit = data / "hit.bin"
    miss = data / "miss.bin"
    hits = list(words(hit))
    misses = list(words(miss))
    assert len(hits) == len(misses) == count
    assert all(k in rows for k in hits) and not any(k in rows for k in misses)
    hit_total = sum(rows[k] for k in hits) & MASK
    iterate = sum(k ^ v for k, v in rows.items()) & MASK
    return count, {
        "random_insert": (random_insert, all_keys, count, total),
        "sequential_insert": (sequential, all_keys, count, total),
        "get_hit": (random_insert, hit, count, hit_total),
        "get_miss": (random_insert, miss, 0, 0),
        "iterate": (random_insert, "-", count, iterate),
    }


def invoke(args):
    return subprocess.run(list(map(str, args)), capture_output=True, text=True,
                          timeout=180, check=False)


def measure(args, mode, case, system, count):
    data, probes, n, checksum = case
    if system == "Rust BBTree-unsync":
        with tempfile.TemporaryDirectory() as output:
            result = invoke([args.rust, "ci", "--map", "bbtree-unsync",
                             "--key", "u64", "--value", "u64", "--size",
                             "1M" if count == 1_000_000 else str(count),
                             "--op", mode, "--reps", "1", "--out", output])
            rows = []
            for path in Path(output).glob("*.csv"):
                with path.open() as file:
                    rows.extend(csv.DictReader(file))
            valid = (len(rows) == 1 and rows[0]["status"] == "ok"
                     and int(rows[0]["operations"]) == count
                     and rows[0]["map"] == "bbtree-unsync")
            ns = int(rows[0]["elapsed_ns"]) if valid else None
    elif system == "Blood":
        result = invoke([args.blood, data, mode, probes])
        fields = result.stdout.split()
        valid = (len(fields) == 4 and fields[0] == mode
                 and tuple(map(int, fields[1:3])) == (n, checksum))
        ns = int(fields[3]) if valid else None
    else:
        names = {"random_insert": args.insert, "sequential_insert": args.insert,
                 "get_hit": args.lookup, "get_miss": args.lookup,
                 "iterate": args.iterate}
        expected = (checksum, 0) if mode == "iterate" else (n, checksum)
        result = invoke([args.lang / names[mode], data, *expected,
                         1 if mode == "iterate" else probes])
        fields = result.stdout.split()
        valid = len(fields) == 5 and tuple(map(int, fields[:2])) == expected
        if mode in ("random_insert", "sequential_insert"):
            valid = valid and fields[3:] == ["1", "3"]
        ns = int(fields[2]) if valid else None
    valid = valid and result.returncode == 0 and (system == "Rust BBTree-unsync" or not result.stderr)
    return dict(system=system, mode=mode, elapsed_ns=ns if valid else None,
                valid=valid, status=result.returncode, stdout=result.stdout,
                stderr=result.stderr, load=os.getloadavg() if hasattr(os, "getloadavg") else None)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--data", type=Path, required=True)
    parser.add_argument("--lang", type=Path, required=True, help="Directory containing Lang executables")
    parser.add_argument("--insert", default="bbtree-insert", help="Insert executable name")
    parser.add_argument("--lookup", default="bbtree-lookup", help="Lookup executable name")
    parser.add_argument("--iterate", default="bbtree-iterate", help="Iterate executable name")
    parser.add_argument("--rust", type=Path, required=True)
    parser.add_argument("--blood", type=Path)
    parser.add_argument("--system", choices=SYSTEMS, action="append")
    parser.add_argument("--results", type=Path, required=True)
    parser.add_argument("--rounds", type=int, default=5)
    parser.add_argument("--op", choices=OPERATIONS, action="append")
    args = parser.parse_args()
    assert args.rounds > 0
    systems = tuple(args.system or SYSTEMS)
    if "Blood" in systems and args.blood is None:
        parser.error("--blood is required when measuring Blood")
    count, cases = workload(args.data)
    selected = args.op or OPERATIONS
    rows = []
    for round_number in range(args.rounds):
        shift = round_number % len(systems)
        for mode in selected:
            for system in systems[shift:] + systems[:shift]:
                row = measure(args, mode, cases[mode], system, count)
                row["round"] = round_number
                rows.append(row)
                args.results.write_text(json.dumps(rows, indent=2) + "\n")
                print(mode, system, row["elapsed_ns"], flush=True)
                if not row["valid"]:
                    raise RuntimeError(f"Failed observation: {row}")
    for mode in selected:
        print(mode, {system: round(statistics.median(
            row["elapsed_ns"] / 1e6 for row in rows
            if row["mode"] == mode and row["system"] == system), 3)
            for system in systems})


if __name__ == "__main__":
    main()

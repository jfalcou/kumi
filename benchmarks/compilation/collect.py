#!/usr/bin/env python3
##======================================================================================================================
##  KUMI - Compact C++20 Tuple Toolbox
##  Copyright : KUMI Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
"""Turn the compile cost of the benchmark units into the measurement that plot.py draws.

    collect.py <kumi-bench-compile-cost.csv> <results.json> --commit <sha> --compiler <version> --library <version>
    collect.py <build directory> <results.json> --commit <sha> --compiler <version> --library <version>

The CSV is the report of clang, and a build directory has the .time files measure.py writes.
"""
import argparse
import csv
import datetime
import json
import pathlib
import re
import statistics

UNIT = re.compile(r"/(kumi|std|std26)/(hetero|homo|array|record)/(\w+)\.(\d+)\.(\d+)\.cpp\.o$")
HEADER = re.compile(r"/headers/(\w+)\.(\d+)\.cpp\.o$")


def units(source):
    if pathlib.Path(source).is_dir():
        for path in sorted(pathlib.Path(source).rglob("*.o.time")):
            cpu, rss = path.read_text().split()  # NOSONAR - the build passes the paths of its own tree
            yield str(path.with_suffix("")), int(cpu), int(rss)
        return
    with open(source, newline="") as f:  # NOSONAR - the build passes the paths of its own tree
        for row in csv.reader(f):
            if len(row) == 5 and "clang" in row[0]:
                yield row[1], int(row[3]), int(row[4])


def summary(measures):
    cpu = statistics.median(cpu for cpu, _ in measures)
    rss = max(rss for _, rss in measures)
    return round(cpu / 1e6, 3), round(rss / 1024)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("source")
    parser.add_argument("output")
    parser.add_argument("--commit", required=True)
    parser.add_argument("--compiler", required=True)
    parser.add_argument("--library", required=True)
    args = parser.parse_args()

    runs, includes = {}, {}
    for unit, cpu, rss in units(args.source):
        if match := UNIT.search(unit):
            side, shape, op, size, _ = match.groups()
            runs.setdefault((op, f"{side}_{shape}", int(size)), []).append((cpu, rss))
        elif match := HEADER.search(unit):
            includes.setdefault(match.group(1), []).append((cpu, rss))

    sizes = sorted({size for _, _, size in runs})
    ops = {}
    for (op, series, size), measures in sorted(runs.items()):
        entry = ops.setdefault(op, {}).setdefault(series, {"cpu": [None] * len(sizes), "rss": [None] * len(sizes)})
        i = sizes.index(size)
        entry["cpu"][i], entry["rss"][i] = summary(measures)

    result = {
        "commit": args.commit,
        "date": datetime.datetime.now(datetime.UTC).strftime("%Y-%m-%d"),
        "compiler": args.compiler,
        "library": args.library,
        "repeats": max(len(measures) for measures in runs.values()),
        "sizes": sizes,
        "ops": ops,
        "headers": {name: dict(zip(("cpu", "rss"), summary(measures), strict=True))
                    for name, measures in sorted(includes.items())},
    }
    with open(args.output, "w") as f:  # NOSONAR - the build passes the paths of its own tree
        json.dump(result, f, indent=1, sort_keys=True)
    print(f"{len(ops)} operations at {len(sizes)} sizes and {len(includes)} headers")


if __name__ == "__main__":
    main()

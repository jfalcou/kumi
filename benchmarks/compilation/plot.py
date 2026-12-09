#!/usr/bin/env python3
##======================================================================================================================
##  KUMI - Compact C++20 Tuple Toolbox
##  Copyright : KUMI Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
"""Draw the measurement of collect.py into the HTML blocks of the compile-time page of the documentation.

    plot.py <results.json, its URL, or nothing for placeholders> <dir>
"""
import html
import json
import math
import pathlib
import sys
import urllib.request

KUMI, STD, TUPLE = "#8e5bb5", "#e09f3e", "#3f8f8a"
KINDS = (("Tuple", (("kumi_hetero", "KUMI, heterogeneous", KUMI, ""), ("std_hetero", "std, heterogeneous", STD, ""),
                    ("kumi_homo", "KUMI, homogeneous", KUMI, "5 4"), ("std_homo", "std, homogeneous", STD, "5 4"))),
         ("Power type", (("kumi_array", "kumi::array", KUMI, ""), ("std_array", "std::array", STD, ""))),
         ("Record", (("kumi_record", "kumi::record", KUMI, ""), ("kumi_hetero", "kumi::tuple", TUPLE, ""))))
HERE = pathlib.Path(__file__).parent
WIDTH, HEIGHT = 640, 300
LEFT, RIGHT, TOP, BOTTOM = 52, 16, 16, 46
INK = "#808080"
TYPES = ("bindings", "compare", "get", "instantiate", "make")
AXES = {"bindings": "BENCH_N", "instantiate": "BENCH_N"}
ENTRIES = {"fold": "fold_left"}


def load(source):
    if source.startswith(("http://", "https://")):
        with urllib.request.urlopen(source, timeout=60) as response:
            return json.load(response)
    with open(source) as f:
        return json.load(f)


def step_for(top):
    raw = top / 4
    power = 10 ** math.floor(math.log10(raw))
    return next(m * power for m in (1, 2, 2.5, 5, 10) if m * power >= raw)


def svg_open(height, label):
    return (f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {WIDTH} {height}" font-family="sans-serif" '
            f'font-size="12" role="img" aria-label="{html.escape(label)}" style="display:block;width:85%">')


def measured(op, series):
    return all(key in op and any(v is not None for v in op[key]["cpu"]) for key, *_ in series)


def tabbed(tabs):
    items = "".join(f'<li><b class="tab-title">{html.escape(title)}</b>{body}</li>' for title, body in tabs)
    return f'<div class="tabbed"><ul>{items}</ul></div>\n'


def chart(name, op, sizes, series):
    values = [v for key, *_ in series for v in op[key]["cpu"] if v is not None]
    step = step_for(max(values))
    top = step * math.ceil(max(values) / step)

    def x(n):
        span = math.log2(sizes[-1]) - math.log2(sizes[0])
        return LEFT + (math.log2(n) - math.log2(sizes[0])) / span * (WIDTH - LEFT - RIGHT)

    def at(n):
        if name == "instantiate":
            return f"BENCH_N {n}, {n * 32} types"
        return f"BENCH_N {n}" if name in AXES else f"{n} elements"

    axis = AXES.get(name, "number of elements")

    def y(v):
        return TOP + (1 - v / top) * (HEIGHT - TOP - BOTTOM)

    out = [svg_open(HEIGHT, f"CPU time of {name} by {axis}")]
    tick = 0.0
    while tick <= top + 1e-9:
        out.append(f'<line x1="{LEFT}" x2="{WIDTH - RIGHT}" y1="{y(tick):.1f}" y2="{y(tick):.1f}" stroke="{INK}" '
                   'stroke-opacity="0.3"/>')
        out.append(f'<text x="{LEFT - 6}" y="{y(tick) + 4:.1f}" fill="{INK}" text-anchor="end">{tick:g} s</text>')
        tick += step
    for n in sizes:
        out.append(f'<text x="{x(n):.1f}" y="{HEIGHT - BOTTOM + 18}" fill="{INK}" text-anchor="middle">{n}</text>')
    out.append(f'<text x="{(LEFT + WIDTH - RIGHT) / 2:.1f}" y="{HEIGHT - 6}" fill="{INK}" text-anchor="middle">'
               f'{html.escape(axis[0].upper() + axis[1:])}</text>')
    for key, label, color, dash in series:
        points = " ".join(f"{x(n):.1f},{y(v):.1f}" for n, v in zip(sizes, op[key]["cpu"]) if v is not None)
        dashes = f' stroke-dasharray="{dash}"' if dash else ""
        out.append(f'<polyline points="{points}" fill="none" stroke="{color}" stroke-width="2"{dashes}>'
                   f'<title>{html.escape(label)}</title></polyline>')
        for n, v, m in zip(sizes, op[key]["cpu"], op[key]["rss"]):
            if v is not None:
                out.append(f'<circle cx="{x(n):.1f}" cy="{y(v):.1f}" r="3" fill="{color}">'
                           f'<title>{html.escape(label)}, {at(n)}: {v:.3f} s, {m} MiB</title></circle>')
    out.append("</svg>")
    return "".join(out)


def legend(series):
    items = []
    for _, label, color, dash in series:
        dashes = f' stroke-dasharray="{dash}"' if dash else ""
        items.append(f'<span style="margin-right:1.5em;white-space:nowrap"><svg width="28" height="10">'
                     f'<line x1="0" x2="28" y1="5" y2="5" stroke="{color}" stroke-width="2"{dashes}/></svg> '
                     f'{html.escape(label)}</span>')
    return f'<p>{"".join(items)}</p>\n'


def entry(name):
    group = "kumi_" + ENTRIES.get(name, name)
    return f'<a class="el" href="group__{group.replace("_", "__")}.html">{html.escape(name)}</a>'


def header_of(name):
    lines = (HERE / "headers" / f"{name}.cpp").read_text().splitlines()
    return next((line.split(None, 1)[1] for line in lines if line.startswith("#include")), "an empty unit")


def headers(results):
    rows = [(header_of(name), m) for name, m in sorted(results["headers"].items(), key=lambda kv: kv[1]["cpu"])]
    top = rows[-1][1]["cpu"]
    bar, gap, left = 26, 12, 150
    height = len(rows) * (bar + gap) + gap
    out = [svg_open(height, "CPU time of a unit that includes one header")]
    for i, (label, m) in enumerate(rows):
        y = gap + i * (bar + gap)
        length = m["cpu"] / top * (WIDTH - left - 150)
        color = "#8e5bb5" if label.startswith("<kumi") else "#e09f3e" if label.startswith("<") else INK
        out.append(f'<text x="{left - 8}" y="{y + 17}" fill="{INK}" text-anchor="end">{html.escape(label)}</text>')
        out.append(f'<rect x="{left}" y="{y}" width="{length:.1f}" height="{bar}" fill="{color}"/>')
        out.append(f'<text x="{left + length + 8:.1f}" y="{y + 17}" fill="{INK}">{m["cpu"]:.2f} s, {m["rss"]} MiB'
                   '</text>')
    out.append("</svg>")
    return "".join(out) + "\n"


def table(results):
    last = len(results["sizes"]) - 1
    tabs = []
    for title, series in KINDS:
        for (mine, first, *_), (theirs, second, *_) in zip(series[::2], series[1::2]):
            if title == "Tuple":
                (first, shape), second = first.split(", "), second.split(", ")[0]
                tab = f"{title}, {shape}"
            else:
                tab = title
            head = (f"<tr><th>Operation</th><th>{first}</th><th>{second}</th><th>{second} / {first}</th>"
                    f"<th>{first} growth</th><th>{second} growth</th></tr>")
            rows = []
            for name, op in sorted(results["ops"].items()):
                if not measured(op, series):
                    continue
                a, b = op[mine]["cpu"], op[theirs]["cpu"]
                rows.append(f"<tr><td>{html.escape(name) if name in TYPES else entry(name)}</td>"
                            f"<td>{a[last]:.3f}</td><td>{b[last]:.3f}</td><td>{b[last] / a[last]:.2f}</td>"
                            f"<td>{a[last] - a[0]:+.3f}</td><td>{b[last] - b[0]:+.3f}</td></tr>")
            if rows:
                tabs.append((tab, f'<table class="markdownTable">{head}{"".join(rows)}</table>'))
    return tabbed(tabs)


def meta(results):
    commit = html.escape(results["commit"])
    link = f'<a href="https://github.com/jfalcou/kumi/commit/{commit}"><code>{commit[:8]}</code></a>'
    sizes = results["sizes"]
    listed = ", ".join(str(n) for n in sizes[:-1]) + f", and {sizes[-1]}"
    spread = ""
    if "bindings" in results["ops"]:
        ranges = [max(v) - min(v) for v in (s["cpu"] for s in results["ops"]["bindings"].values()) if None not in v]
        spread = f"<li>Spread of the points of bindings: from {min(ranges):.3f} to {max(ranges):.3f} s</li>"
    return ("<ul>"
            f"<li>Commit: {link}, measured on {html.escape(results['date'])}</li>"
            f"<li>Compiler: {html.escape(results['compiler'])}</li>"
            f"<li>Standard library: {html.escape(results.get('library', 'not recorded'))}</li>"
            f"<li>Sizes: {listed} elements</li>"
            f"<li>Compilations per point: {results['repeats']}</li>"
            f"{spread}"
            "</ul>\n")


def blocks():
    operations = sorted(path.stem for path in (HERE / "kumi").glob("*.cpp"))
    return ("meta", "headers", "table", *operations)


def placeholders(out, text):
    for block in blocks():
        (out / f"bench-{block}.html").write_text("" if block == "table" else f"<p>{text}</p>\n")


def main():
    out = pathlib.Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    if not sys.argv[1]:
        placeholders(out, "This build of the documentation draws no measurement.")
        return
    try:
        results = load(sys.argv[1])
    except OSError as error:
        print(f"plot.py: no measurement at {sys.argv[1]}: {error}", file=sys.stderr)
        placeholders(out, "No measurement of the benchmark is published yet.")
        return

    placeholders(out, "This measurement does not include the operation.")
    (out / "bench-meta.html").write_text(meta(results))
    if results.get("headers"):
        (out / "bench-headers.html").write_text(headers(results))
    (out / "bench-table.html").write_text(table(results))
    for name, op in results["ops"].items():
        tabs = [(title, legend(series) + chart(name, op, results["sizes"], series))
                for title, series in KINDS if measured(op, series)]
        (out / f"bench-{name}.html").write_text(tabbed(tabs))


if __name__ == "__main__":
    main()

#!/usr/bin/env python3
##======================================================================================================================
##  KUMI - Compact C++20 Tuple Toolbox
##  Copyright : KUMI Project Contributors
##  SPDX-License-Identifier: BSL-1.0
##======================================================================================================================
"""Draw the measurement of collect.py into the HTML blocks of the compile-time page of the documentation.

    plot.py <results.json, its URL, or nothing for placeholders> <dir> [<C++26 results.json or its URL>]
"""
import html
import json
import math
import pathlib
import sys
import urllib.request

KUMI, STD, STD26, TUPLE = "#8e5bb5", "#e09f3e", "#3d7cc9", "#3f8f8a"
KINDS = (("Tuple", (("kumi_hetero", "KUMI, heterogeneous", KUMI, ""), ("std_hetero", "std, heterogeneous", STD, ""),
                    ("kumi_homo", "KUMI, homogeneous", KUMI, "5 4"), ("std_homo", "std, homogeneous", STD, "5 4"))),
         ("Power type", (("kumi_array", "kumi::array", KUMI, ""), ("std_array", "std::array", STD, ""))),
         ("Record", (("kumi_record", "kumi::record", KUMI, ""), ("kumi_hetero", "kumi::tuple", TUPLE, ""))))
KINDS26 = (("Tuple", (("kumi_hetero", "KUMI, heterogeneous", KUMI, ""), ("std_hetero", "std, heterogeneous", STD, ""),
                      ("std26_hetero", "C++26 side, heterogeneous", STD26, ""),
                      ("kumi_homo", "KUMI, homogeneous", KUMI, "5 4"), ("std_homo", "std, homogeneous", STD, "5 4"),
                      ("std26_homo", "C++26 side, homogeneous", STD26, "5 4"))),
           ("Power type", (("kumi_array", "kumi::array", KUMI, ""), ("std_array", "std::array", STD, ""),
                           ("std26_array", "C++26 side", STD26, ""))))
PAIRS26 = ((0, 2), (3, 5))
HERE = pathlib.Path(__file__).parent
WIDTH, HEIGHT = 640, 300
LEFT, RIGHT, TOP, BOTTOM = 52, 16, 16, 46
INK = "#808080"
TYPES = ("bindings", "compare", "get", "instantiate", "make")
AXES = {"bindings": "BENCH_N", "instantiate": "BENCH_N"}
ENTRIES = {"fold": "fold_left"}
BENCHMARK = '<a class="el" href="kumi_compile_time.html">compilation benchmark</a>'


def load(source):
    if source.startswith(("http://", "https://")):
        with urllib.request.urlopen(source, timeout=60) as response:
            return json.load(response)
    with open(source) as f:  # NOSONAR - the build passes the paths of its own tree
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
    out.extend(f'<text x="{x(n):.1f}" y="{HEIGHT - BOTTOM + 18}" fill="{INK}" text-anchor="middle">{n}</text>'
               for n in sizes)
    out.append(f'<text x="{(LEFT + WIDTH - RIGHT) / 2:.1f}" y="{HEIGHT - 6}" fill="{INK}" text-anchor="middle">'
               f'{html.escape(axis[0].upper() + axis[1:])}</text>')
    for key, label, color, dash in series:
        points = " ".join(f"{x(n):.1f},{y(v):.1f}" for n, v in zip(sizes, op[key]["cpu"], strict=True) if v is not None)
        dashes = f' stroke-dasharray="{dash}"' if dash else ""
        out.append(f'<polyline points="{points}" fill="none" stroke="{color}" stroke-width="2"{dashes}>'
                   f'<title>{html.escape(label)}</title></polyline>')
        for n, v, m in zip(sizes, op[key]["cpu"], op[key]["rss"], strict=True):
            if v is not None:
                out.append(f'<circle cx="{x(n):.1f}" cy="{y(v):.1f}" r="3" fill="{color}">'
                           f'<title>{html.escape(label)}, {at(n)}: {v:.3f} s, {m} MiB</title></circle>')
    out.append("</svg>")
    return "".join(out)


def legend_item(label, color, dash):
    dashes = f' stroke-dasharray="{dash}"' if dash else ""
    return (f'<span style="display:flex;align-items:center;gap:0.4em"><svg width="28" height="10" style="flex:none">'
            f'<line x1="0" x2="28" y1="5" y2="5" stroke="{color}" stroke-width="2"{dashes}/></svg>'
            f'<span>{html.escape(label)}</span></span>')


def legend(series):
    sides = len({color for _, _, color, _ in series})
    items = "".join(legend_item(label, color, dash) for _, label, color, dash in series)
    return (f'<p style="display:grid;grid-template-columns:repeat({sides},minmax(0,max-content));gap:0.2em 1em;'
            f'overflow-wrap:anywhere">{items}</p>\n')


def entry(name):
    group = "kumi_" + ENTRIES.get(name, name)
    return f'<a class="el" href="group__{group.replace("_", "__")}.html">{html.escape(name)}</a>'


def header_of(name):
    lines = (HERE / "headers" / f"{name}.cpp").read_text().splitlines()
    return next((line.split(None, 1)[1] for line in lines if line.startswith("#include")), "an empty unit")


def header_color(label):
    if label.startswith("<kumi"):
        return KUMI
    return STD if label.startswith("<") else INK


def headers(results):
    rows = [(header_of(name), m) for name, m in sorted(results["headers"].items(), key=lambda kv: kv[1]["cpu"])]
    top = rows[-1][1]["cpu"]
    bar, gap, left = 26, 12, 150
    height = len(rows) * (bar + gap) + gap
    out = [svg_open(height, "CPU time of a unit that includes one header")]
    for i, (label, m) in enumerate(rows):
        y = gap + i * (bar + gap)
        length = m["cpu"] / top * (WIDTH - left - 150)
        out.extend((f'<text x="{left - 8}" y="{y + 17}" fill="{INK}" text-anchor="end">{html.escape(label)}</text>',
                    f'<rect x="{left}" y="{y}" width="{length:.1f}" height="{bar}" fill="{header_color(label)}"/>',
                    f'<text x="{left + length + 8:.1f}" y="{y + 17}" fill="{INK}">{m["cpu"]:.2f} s, {m["rss"]} MiB'
                    '</text>'))
    out.append("</svg>")
    return "".join(out) + "\n"


def table_row(name, a, b):
    last = len(a) - 1
    return (f"<tr><td>{html.escape(name) if name in TYPES else entry(name)}</td>"
            f"<td>{a[last]:.3f}</td><td>{b[last]:.3f}</td><td>{b[last] / a[last]:.2f}</td>"
            f"<td>{a[last] - a[0]:+.3f}</td><td>{b[last] - b[0]:+.3f}</td></tr>")


def pair_table(results, title, series, mine, theirs, suffix=""):
    (key, label, *_), (other, other_label, *_) = mine, theirs
    if title == "Tuple":
        (label, shape), other_label = label.split(", "), other_label.split(", ")[0]
        title = f"{title}, {shape}"
    title += suffix
    head = (f"<tr><th>Operation</th><th>{label}</th><th>{other_label}</th><th>{other_label} / {label}</th>"
            f"<th>{label} growth</th><th>{other_label} growth</th></tr>")
    rows = [table_row(name, op[key]["cpu"], op[other]["cpu"])
            for name, op in sorted(results["ops"].items()) if measured(op, series)]
    return title, f'<table class="markdownTable">{head}{"".join(rows)}</table>' if rows else None


def table(results, cxx26):
    tabs = [pair_table(results, title, series, mine, theirs)
            for title, series in KINDS for mine, theirs in zip(series[::2], series[1::2], strict=True)]
    if cxx26:
        tabs += [pair_table(cxx26, title, series, series[a], series[b], ", C++26")
                 for title, series in KINDS26 for a, b in PAIRS26 if b < len(series)]
    return tabbed(tab for tab in tabs if tab[1])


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
    return ("meta", "meta-cxx26", "headers", "headers-cxx26", "table", *operations)


def write(out, block, text):
    (out / f"bench-{block}.html").write_text(text)  # NOSONAR - the build passes the paths of its own tree


def placeholders(out, text):
    for block in blocks():
        write(out, block, "" if block == "table" else f"<p>{text}</p>\n")


def charts(name, op, sizes, kinds):
    return tabbed((title, legend(series) + chart(name, op, sizes, series)) for title, series in kinds
                  if measured(op, series))


def load_cxx26(out):
    write(out, "meta-cxx26", "<p>No C++26 measurement of the benchmark is published yet.</p>\n")
    if len(sys.argv) < 4 or not sys.argv[3]:
        return None
    try:
        return load(sys.argv[3])
    except OSError as error:
        print(f"plot.py: no C++26 measurement at {sys.argv[3]}: {error}", file=sys.stderr)
        return None


def main():
    out = pathlib.Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)  # NOSONAR - the build passes the paths of its own tree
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
    write(out, "meta", meta(results))
    cxx26 = load_cxx26(out)
    if cxx26:
        write(out, "meta-cxx26", meta(cxx26))
        if cxx26.get("headers"):
            write(out, "headers-cxx26", headers(cxx26))
    if results.get("headers"):
        write(out, "headers", headers(results))
    write(out, "table", table(results, cxx26))
    for name, op in results["ops"].items():
        text = charts(name, op, results["sizes"], KINDS)
        if cxx26 and any(measured(cxx26["ops"].get(name, {}), series) for _, series in KINDS26):
            text = (f"<p>Measured with clang at C++20 by the {BENCHMARK}:</p>\n{text}"
                    "<p>Measured with g++ 16 at C++26, with the C++26 side, on a time scale of its own:</p>\n"
                    + charts(name, cxx26["ops"][name], cxx26["sizes"], KINDS26))
        write(out, name, text)


if __name__ == "__main__":
    main()

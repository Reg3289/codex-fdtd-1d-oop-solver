#!/usr/bin/env python3
"""Render FDTD probe CSV output as a lightweight SVG plot.

The solver writes fdtd_probes_results.csv with columns:
TimeStep, Probe1_Ez, Probe2_Ez.
This script turns that CSV into assets/fdtd_probe_trace.svg for README use.
"""

import argparse
import csv
from pathlib import Path


def read_rows(csv_path: Path, stride: int):
    rows = []
    with csv_path.open(newline="", encoding="utf-8") as csv_file:
        reader = csv.DictReader(csv_file)
        required = {"TimeStep", "Probe1_Ez", "Probe2_Ez"}
        missing = required.difference(reader.fieldnames or [])
        if missing:
            raise ValueError(f"CSV missing required columns: {', '.join(sorted(missing))}")

        for index, row in enumerate(reader):
            if index % stride == 0:
                rows.append((int(row["TimeStep"]), float(row["Probe1_Ez"]), float(row["Probe2_Ez"])))

    if len(rows) < 2:
        raise ValueError("CSV does not contain enough rows to plot.")
    return rows


def render_svg(rows, title: str) -> str:
    width, height = 960, 420
    left, right, top, bottom = 76, 28, 38, 58
    plot_w = width - left - right
    plot_h = height - top - bottom

    xs = [row[0] for row in rows]
    ys = [row[1] for row in rows] + [row[2] for row in rows]
    xmin, xmax = min(xs), max(xs)
    ymin, ymax = min(ys), max(ys)
    pad = (ymax - ymin) * 0.08 or 1.0
    ymin -= pad
    ymax += pad

    def sx(x):
        return left + (x - xmin) / (xmax - xmin) * plot_w

    def sy(y):
        return top + (ymax - y) / (ymax - ymin) * plot_h

    def path_for(column):
        points = [f"{sx(row[0]):.2f},{sy(row[column]):.2f}" for row in rows]
        return "M " + " L ".join(points)

    grid_lines = []
    labels = []
    for index in range(6):
        x = left + plot_w * index / 5
        step = int(xmin + (xmax - xmin) * index / 5)
        grid_lines.append(f'<line x1="{x:.1f}" y1="{top}" x2="{x:.1f}" y2="{top + plot_h}" class="grid"/>')
        labels.append(f'<text x="{x:.1f}" y="{height - 22}" text-anchor="middle" class="tick">{step}</text>')

    for index in range(5):
        y = top + plot_h * index / 4
        value = ymax - (ymax - ymin) * index / 4
        grid_lines.append(f'<line x1="{left}" y1="{y:.1f}" x2="{left + plot_w}" y2="{y:.1f}" class="grid"/>')
        labels.append(f'<text x="{left - 10}" y="{y + 4:.1f}" text-anchor="end" class="tick">{value:.2g}</text>')

    return f'''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {width} {height}" role="img" aria-labelledby="title desc">
<title id="title">1D FDTD probe electric-field trace</title>
<desc id="desc">Electric field recorded by two probes over FDTD time steps.</desc>
<style>
  .bg {{ fill: #fbfbf8; }}
  .axis {{ stroke: #252525; stroke-width: 1.4; }}
  .grid {{ stroke: #d8d8d2; stroke-width: 1; }}
  .tick {{ fill: #555; font: 13px Arial, sans-serif; }}
  .title {{ fill: #202020; font: 700 20px Arial, sans-serif; }}
  .label {{ fill: #333; font: 14px Arial, sans-serif; }}
  .probe1 {{ fill: none; stroke: #1261a6; stroke-width: 2.2; }}
  .probe2 {{ fill: none; stroke: #c6472c; stroke-width: 2.2; }}
  .legend {{ fill: #333; font: 14px Arial, sans-serif; }}
</style>
<rect class="bg" x="0" y="0" width="{width}" height="{height}"/>
<text x="{left}" y="24" class="title">{title}</text>
{''.join(grid_lines)}
<line x1="{left}" y1="{top}" x2="{left}" y2="{top + plot_h}" class="axis"/>
<line x1="{left}" y1="{top + plot_h}" x2="{left + plot_w}" y2="{top + plot_h}" class="axis"/>
<path d="{path_for(1)}" class="probe1"/>
<path d="{path_for(2)}" class="probe2"/>
{''.join(labels)}
<text x="{left + plot_w / 2}" y="{height - 4}" text-anchor="middle" class="label">Time step</text>
<text x="18" y="{top + plot_h / 2}" text-anchor="middle" transform="rotate(-90 18 {top + plot_h / 2})" class="label">Ez amplitude</text>
<line x1="{width - 235}" y1="24" x2="{width - 195}" y2="24" class="probe1"/><text x="{width - 188}" y="29" class="legend">Probe 1</text>
<line x1="{width - 120}" y1="24" x2="{width - 80}" y2="24" class="probe2"/><text x="{width - 73}" y="29" class="legend">Probe 2</text>
</svg>
'''


def main():
    parser = argparse.ArgumentParser(description="Plot FDTD probe CSV output as SVG.")
    parser.add_argument("--csv", default="fdtd_probes_results.csv", type=Path, help="Input probe CSV path.")
    parser.add_argument("--out", default="assets/fdtd_probe_trace.svg", type=Path, help="Output SVG path.")
    parser.add_argument("--stride", default=20, type=int, help="Plot every Nth CSV row to keep SVG compact.")
    parser.add_argument("--title", default="Fabry-Perot cavity response: probe Ez vs. time")
    args = parser.parse_args()

    if args.stride <= 0:
        raise ValueError("--stride must be positive.")

    rows = read_rows(args.csv, args.stride)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(render_svg(rows, args.title), encoding="utf-8")
    print(f"Wrote {args.out} from {args.csv} using {len(rows)} plotted points.")


if __name__ == "__main__":
    main()

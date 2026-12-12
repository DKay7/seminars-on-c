import argparse
import math
import subprocess
from pathlib import Path
from statistics import median

from matplotlib.figure import Figure


RUNS = 5


def read_timings(command, lengths):
    result = subprocess.run(
        command, check=True, stdout=subprocess.PIPE, text=True
    )
    timings = {}
    for line in result.stdout.splitlines():
        fields = line.split()
        if fields[:1] == ["strlen"]:
            _, size, own, system = fields
            length = int(size)
            values = (float(own), float(system))
            if length < 0 or length in timings or any(
                not math.isfinite(value) or value <= 0 for value in values
            ):
                raise ValueError(f"Invalid strlen result: {line}")
            timings[length] = values
    if timings.keys() != set(lengths):
        raise ValueError("The benchmark did not return every requested length")
    return timings


def save_plot(lengths, series, time_scale, output):
    figure = Figure(figsize=(7, 4.5), layout="constrained")
    axes = figure.subplots()
    for name, times in series.items():
        axes.plot(lengths, times, label=name)

    axes.set_title(f"strlen performance ({time_scale} time) · median of {RUNS} runs")
    axes.set_xlabel("String length (bytes)")
    axes.set_ylabel("CPU time (ns/call)")
    axes.set_yscale(time_scale)
    if time_scale == "linear":
        axes.set_ylim(bottom=0)
    axes.margins(x=0.02)
    axes.set_xlim(left=0)
    axes.grid(alpha=0.25)
    axes.legend()
    figure.savefig(output, dpi=180)


def plot(benchmark, output_dir):
    points = 1000
    max_length = 10_000
    lengths = [round(index * max_length / (points - 1)) for index in range(points)]
    command = [benchmark, "--strlen", *map(str, lengths)]
    runs = [read_timings(command, lengths) for _ in range(RUNS)]
    series = {}
    for index, name in enumerate(("my_strlen", "libc strlen")):
        series[name] = [median(run[length][index] for run in runs) for length in lengths]

    save_plot(lengths, series, "linear", output_dir / "strlen.png")
    save_plot(lengths, series, "log", output_dir / "strlen-log.png")


def main():
    parser = argparse.ArgumentParser(
        description="Plot strlen timings from the C benchmark"
    )
    parser.add_argument(
        "benchmark", type=Path, help="path to the string-benchmark executable"
    )
    args = parser.parse_args()
    plot(args.benchmark.resolve(), Path(__file__).parent)


if __name__ == "__main__":
    main()

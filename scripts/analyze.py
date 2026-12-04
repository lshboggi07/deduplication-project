import csv
import statistics
from collections import defaultdict
from pathlib import Path
import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt

Path("figures").mkdir(exist_ok=True)

algorithms = ["Brute Force", "Sort + Scan", "Hash Set"]
rates = [0, 10, 50, 90]

colors = {
    "Brute Force": "#D9534F",
    "Sort + Scan": "#3674B5",
    "Hash Set": "#26965C"
}

markers = {
    "Brute Force": "o",
    "Sort + Scan": "s",
    "Hash Set": "^"
}

times = defaultdict(list)
memory = defaultdict(list)

with open("results/time_raw.csv") as f:
    for r in csv.DictReader(f):
        key = (int(r["n"]), int(r["dup_rate"]), r["algorithm"])
        times[key].append(float(r["time_ms"]))

with open("results/memory_raw.csv") as f:
    for r in csv.DictReader(f):
        key = (int(r["n"]), int(r["dup_rate"]), r["algorithm"])
        memory[key].append(float(r["peak_kib"]))

assert len(times) == 76
assert set(times) == set(memory)
assert all(len(v) == 15 for v in times.values())
assert all(len(v) == 3 for v in memory.values())

summary = {}

with open("results/summary.csv", "w", newline="") as f:
    writer = csv.writer(f)
    writer.writerow([
        "n", "dup_rate", "u", "algorithm",
        "median_ms", "min_ms", "max_ms",
        "max_memory_kib"
    ])

    for key in sorted(times):
        n, d, a = key
        values = times[key]

        row = {
            "median": statistics.median(values),
            "min": min(values),
            "max": max(values),
            "memory": max(memory[key])
        }

        summary[key] = row

        writer.writerow([
            n, d, n * (100 - d) // 100, a,
            row["median"], row["min"],
            row["max"], row["memory"]
        ])

plt.rcParams.update({
    "font.size": 11,
    "axes.grid": True,
    "grid.alpha": 0.25,
    "figure.dpi": 150
})

def save(name):
    plt.tight_layout()
    plt.savefig("figures/" + name + ".png",
                dpi=200, bbox_inches="tight")
    plt.savefig("figures/" + name + ".pdf",
                bbox_inches="tight")
    plt.close()
    print("[SAVED]", name)

# Figure 1-4: Runtime vs input size
for d in rates:
    plt.figure(figsize=(8, 5))

    for a in algorithms:
        ns = sorted(n for n, r, m in summary
                    if r == d and m == a and n <= 10000)

        ys = [summary[n, d, a]["median"] for n in ns]
        low = [summary[n, d, a]["min"] for n in ns]
        high = [summary[n, d, a]["max"] for n in ns]

        plt.plot(ns, ys, label=a, color=colors[a],
                 marker=markers[a], linewidth=2)

        plt.fill_between(ns, low, high,
                         color=colors[a], alpha=0.12)

    plt.xscale("log")
    plt.yscale("log")
    plt.xlabel("Input size (n)")
    plt.ylabel("Execution time (ms)")
    plt.title(f"Runtime Comparison - Duplicate Rate {d}%")
    plt.legend()
    save(f"runtime_dup_{d}")

# Figure 5: Runtime vs duplicate rate
plt.figure(figsize=(8, 5))

for a in algorithms:
    ys = [summary[10000, d, a]["median"] for d in rates]
    plt.plot(rates, ys, label=a, color=colors[a],
             marker=markers[a], linewidth=2)

plt.yscale("log")
plt.xticks(rates)
plt.xlabel("Duplicate rate (%)")
plt.ylabel("Execution time (ms)")
plt.title("Effect of Duplicate Rate (n = 10,000)")
plt.legend()
save("runtime_vs_duplication")

# Figure 6: Memory vs input size
plt.figure(figsize=(8, 5))

for a in algorithms:
    ns = [100, 500, 1000, 5000, 10000]
    ys = [summary[n, 0, a]["memory"] for n in ns]

    plt.plot(ns, ys, label=a, color=colors[a],
             marker=markers[a], linewidth=2)

plt.xscale("log")
plt.yscale("log")
plt.xlabel("Input size (n)")
plt.ylabel("Peak allocated memory (KiB)")
plt.title("Memory Comparison - No Duplicates")
plt.legend()
save("memory_vs_size")

# Figure 7: Memory vs unique elements
plt.figure(figsize=(8, 5))

for a in algorithms:
    points = sorted(
        (10000 * (100 - d) // 100,
         summary[10000, d, a]["memory"])
        for d in rates
    )

    plt.plot(
        [p[0] for p in points],
        [p[1] for p in points],
        label=a, color=colors[a],
        marker=markers[a], linewidth=2
    )

plt.xlabel("Number of unique elements (u)")
plt.ylabel("Peak allocated memory (KiB)")
plt.title("Memory vs Unique Elements (n = 10,000)")
plt.legend()
save("memory_vs_unique")

# Figure 8: Extended experiment
plt.figure(figsize=(8, 5))

for a in ["Sort + Scan", "Hash Set"]:
    for d, style in [(0, "-"), (90, "--")]:
        ns = [10000, 50000, 100000]
        ys = [summary[n, d, a]["median"] for n in ns]

        plt.plot(
            ns, ys, label=f"{a} ({d}%)",
            color=colors[a], linestyle=style,
            marker=markers[a], linewidth=2
        )

plt.xscale("log")
plt.yscale("log")
plt.xlabel("Input size (n)")
plt.ylabel("Execution time (ms)")
plt.title("Extended Experiment - Up to 100,000 Elements")
plt.legend()
save("extended_runtime")

print("\n=== KEY RESULTS ===")

for n in [100, 10000, 100000]:
    for d in rates:
        print(f"\nn={n}, duplicate={d}%")
        for a in algorithms:
            if (n, d, a) in summary:
                s = summary[n, d, a]
                print(
                    f"{a:12s} | "
                    f"{s['median']:.6f} ms | "
                    f"{s['memory']:.3f} KiB"
                )

print("\nAll analysis completed.")

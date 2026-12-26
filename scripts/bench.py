import re
import matplotlib.colors as mcolors
import matplotlib.pyplot as plt

with open("bench.txt", "r") as f:
    data = f.readlines()

r = r"(\S+) ((?:FP|MPFR)\S+)\s+avg: (\S+) min: (\S+) max: (\S+) dev: (\S+)"
points = []
for line in data:
    match = re.match(r, line)

    if match is not None:
        # print(match.groups())
        label, ftype, avg, mi, ma, dev = match.groups()
        mi = float(mi)

        if ftype.startswith("MPFR"):
            size = int(ftype[4:])
            base_bits = 0  # sentinel: MPFR has no fixed base type, gets its own color
        else:
            size = eval(ftype[2:].replace("x", "*"))
            n_limbs = int(ftype[2:].split("x")[1]) if "x" in ftype else 1
            base_bits = size // n_limbs

        if label.startswith("SEQ"):
            panel = 0
        elif label.startswith("THROUGHPUT"):
            panel = 1
        else:  # AXPY
            panel = 2
        op = label.split("_")[-1] if "_" in label else label

        points.append((panel, op, size, mi, base_bits, ftype))

markers = {"ADD": "o", "MUL": "^", "AXPY": "s"}
titles = ["sequential add/mul", "throughput add/mul", "axpy"]
bases = sorted({p[4] for p in points})
mids = [(bases[i] + bases[i + 1]) / 2 for i in range(len(bases) - 1)]
bounds = [bases[0] - 1] + mids + [bases[-1] + 1]
cmap = mcolors.ListedColormap(plt.get_cmap("tab10").colors[:len(bases)])
norm = mcolors.BoundaryNorm(bounds, cmap.N)

fig, axes = plt.subplots(1, 3, sharey=True, figsize=(18, 6))
sc = None
for panel in range(3):
    ax = axes[panel]
    ax.set_title(titles[panel])
    for op in dict.fromkeys(p[1] for p in points if p[0] == panel):
        pts = [p for p in points if p[0] == panel and p[1] == op]
        sc = ax.scatter([p[2] for p in pts], [p[3] for p in pts],
                        c=[p[4] for p in pts], cmap=cmap, norm=norm,
                        marker=markers.get(op, "o"), label=op)
        for p in pts:
            ax.annotate(p[5], (p[2], p[3]), textcoords="offset points",
                        xytext=(5, 5), fontsize=8)
    ax.set_xlabel("fpoint size (bits)")
    ax.set_yscale("log")
    ax.grid()
    ax.legend(title="operation")
axes[0].set_ylabel("time (cycles / op, min)")
cb = fig.colorbar(sc, ax=axes, label="base type size (bits)", ticks=bases)
cb.ax.set_yticklabels(["MPFR" if b == 0 else str(b) for b in bases])
plt.show()

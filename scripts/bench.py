import re
import matplotlib.colors as mcolors
import matplotlib.pyplot as plt

with open("bench.txt", "r") as f:
    data = f.readlines()

r = r"(...) (\S+)\s*avg: (\S+) min: (\S+) max: (\S+) dev: (\S+)"
points = []
for line in data:
    match = re.match(r, line)

    if match is not None:
        # print(match.groups())
        op, ftype, avg, mi, ma, dev = match.groups()
        avg = float(avg)
        mi = float(mi)
        ma = float(ma)
        dev = float(dev)

        size = eval(ftype[2:].replace("x", "*"))
        n_limbs = int(ftype[2:].split("x")[1]) if "x" in ftype else 1
        base_bits = size // n_limbs

        points.append((op, size, avg, base_bits, ftype, dev))

markers = {"ADD": "o", "MUL": "^"}
bases = sorted({p[3] for p in points})
mids = [(bases[i] + bases[i + 1]) / 2 for i in range(len(bases) - 1)]
bounds = [bases[0] - 1] + mids + [bases[-1] + 1]
cmap = mcolors.ListedColormap(plt.get_cmap("tab10").colors[:len(bases)])
norm = mcolors.BoundaryNorm(bounds, cmap.N)
sc = None
for op in dict.fromkeys(p[0] for p in points):
    pts = [p for p in points if p[0] == op]
    cs = [p[3] for p in pts]
    sc = plt.scatter([p[1] for p in pts], [p[2] for p in pts],
                     c=cs, cmap=cmap, norm=norm,
                     marker=markers.get(op, "o"), label=op)
    plt.errorbar([p[1] for p in pts], [p[2] for p in pts],
                 yerr=[p[5] for p in pts], fmt="none",
                 ecolor="gray", capsize=2, alpha=0.8)
for op, size, avg, base_bits, ftype, dev in points:
    plt.annotate(ftype, (size, avg), textcoords="offset points", xytext=(5, 5), fontsize=8)

plt.xlabel("fpoint size (bits)")
plt.ylabel("time (cycles / op)")
plt.yscale("log")
plt.grid()
plt.colorbar(sc, label="base type size (bits)", ticks=bases)
plt.legend(title="operation")
plt.show()

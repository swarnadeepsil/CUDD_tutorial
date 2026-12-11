# python CUDD_tutorial/plot/lesson13_performance.py
import csv
import matplotlib.pyplot as plt


# ============================================================
# Read CSV data
# ============================================================

filename = "./CUDD_tutorial/result/alu_performance.csv"

steps = []
times = []
live_nodes = []
peak_nodes = []

with open(filename, "r") as file:
    reader = csv.DictReader(file)

    for row in reader:
        steps.append(row["Step"])
        times.append(float(row["Time"]))
        live_nodes.append(int(row["LiveNodes"]))
        peak_nodes.append(int(row["PeakNodes"]))


# ============================================================
# Plot 1: Live Nodes vs Time
# ============================================================

plt.figure(figsize=(10, 6))

plt.plot(
    times,
    live_nodes,
    marker="o",
    markersize=4
)

plt.xlabel("Time (seconds)")
plt.ylabel("Number of Live BDD Nodes")
plt.title("BDD Live Node Growth During ALU Verification")

plt.grid(True)
plt.tight_layout()

plt.savefig(
    "./CUDD_tutorial/result/live_nodes_vs_time_performance.png",
    dpi=300
)

plt.show()


# ============================================================
# Plot 2: Peak Nodes vs Time
# ============================================================

plt.figure(figsize=(10, 6))

plt.plot(
    times,
    peak_nodes,
    marker="o",
    markersize=4
)

plt.xlabel("Time (seconds)")
plt.ylabel("Peak BDD Nodes")
plt.title("BDD Peak Node Growth During ALU Verification")

plt.grid(True)
plt.tight_layout()

plt.savefig(
    "./CUDD_tutorial/result/peak_nodes_vs_time_performance.png",
    dpi=300
)

plt.show()


# ============================================================
# Plot 3: Live Nodes vs Benchmark Step
# ============================================================

plt.figure(figsize=(12, 6))

plt.plot(
    range(len(steps)),
    live_nodes,
    marker="o",
    markersize=4
)

plt.xlabel("Benchmark Step")
plt.ylabel("Number of Live BDD Nodes")
plt.title("Live BDD Nodes Across ALU Construction and Verification")

plt.grid(True)
plt.tight_layout()

plt.savefig(
    "./CUDD_tutorial/result/live_nodes_vs_step_performance.png",
    dpi=300
)

plt.show()


# ============================================================
# Plot 4: Peak Nodes vs Benchmark Step
# ============================================================

plt.figure(figsize=(12, 6))

plt.plot(
    range(len(steps)),
    peak_nodes,
    marker="o",
    markersize=4
)

plt.xlabel("Benchmark Step")
plt.ylabel("Peak BDD Nodes")
plt.title("Peak BDD Nodes Across ALU Construction and Verification")

plt.grid(True)
plt.tight_layout()

plt.savefig(
    "./CUDD_tutorial/result/peak_nodes_vs_step_performance.png",
    dpi=300
)

plt.show()
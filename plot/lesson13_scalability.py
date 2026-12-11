# python CUDD_tutorial/plot/lesson13_scalability.py

import pandas as pd
import matplotlib.pyplot as plt


# ==========================================
# Load CSV data
# ==========================================

file = "CUDD_tutorial/result/alu_scalability.csv"

df = pd.read_csv(file)

print(df)


# ==========================================
# Plot 1: Peak Nodes vs N
# ==========================================

plt.figure(figsize=(8, 5))

plt.plot(
    df["N"],
    df["PeakNodes"],
    marker="o"
)

plt.xlabel("ALU Width (N)")
plt.ylabel("Peak BDD Nodes")
plt.title("Peak BDD Nodes vs ALU Width")

plt.grid(True)
plt.tight_layout()

plt.savefig("CUDD_tutorial/plot/peak_nodes_vs_N.png", dpi=300)
plt.show()


# ==========================================
# Plot 2: Runtime vs N
# ==========================================

plt.figure(figsize=(8, 5))

plt.plot(
    df["N"],
    df["Runtime"],
    marker="o"
)

plt.xlabel("ALU Width (N)")
plt.ylabel("Runtime (seconds)")
plt.title("Runtime vs ALU Width")

plt.grid(True)
plt.tight_layout()

plt.savefig("CUDD_tutorial/plot/runtime_vs_N.png", dpi=300)
plt.show()


# ==========================================
# Plot 3: Live Nodes vs N
# ==========================================

plt.figure(figsize=(8, 5))

plt.plot(
    df["N"],
    df["LiveNodes"],
    marker="o"
)

plt.xlabel("ALU Width (N)")
plt.ylabel("Live BDD Nodes")
plt.title("Live BDD Nodes vs ALU Width")

plt.grid(True)
plt.tight_layout()

plt.savefig("CUDD_tutorial/plot/live_nodes_vs_N.png", dpi=300)
plt.show()
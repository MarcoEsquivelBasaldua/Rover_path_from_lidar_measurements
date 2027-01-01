import pandas as pd
import matplotlib.pyplot as plt
from pathlib import Path

csv_path = Path(__file__).resolve().parent.parent / "results" / "cartesian_points.csv"
df = pd.read_csv(csv_path)

scans = [
    group[["x", "y"]].to_numpy()
    for _, group in df.groupby("scan", sort=False)
]

print(scans[0].T)

frame0 = scans[17].T
frame1 = scans[18].T

fig, ax = plt.subplots(figsize=(8, 4.5), layout="constrained")
ax.scatter(frame0[0], frame0[1], color='b', label="Sprev")
ax.scatter(frame1[0], frame1[1], color='r', label='Snew')
ax.set_title("Consecutive Scans")
ax.grid()
ax.legend()
output_path = csv_path.parent.parent / "img" / "consecutiveScans.png"
plt.savefig(output_path)
plt.show()
#print(f"Saved plot to {output_path}")

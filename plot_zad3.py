import numpy as np
import matplotlib.pyplot as plt
import pandas as pd
import matplotlib.patches as patches


psi = pd.read_csv(".\zad3\psi.txt", delim_whitespace=True, header=None)
u = pd.read_csv("./zad3/u.txt", delim_whitespace=True, header=None).values

x0, y0 = -0.05, -0.4
x1, y1 = 0.05, 0.1
x = np.linspace(-100, 150, 251)/100
y = np.linspace(-40, 40, 81)/100

fig, ax = plt.subplots()
kontury = ax.contour(x, y, psi, levels=50)
cbar = plt.colorbar(kontury, ax=ax)
cbar.set_label(r"$\psi$", fontsize=20)
cbar.ax.tick_params(labelsize=14)
ax.plot([-1, 1.5], [-0.4, -0.4], 'black', lw=2, label="Rura (dół)")
ax.plot([-1, 1.5], [0.4, 0.4], 'black', lw=2, label="Rura (góra)")
rect = patches.Rectangle((x0, y0), x1 - x0, y1 - y0,
                            linewidth=1, edgecolor='black', facecolor='black', alpha=1, zorder=10)
ax.add_patch(rect)

ax.set_xlabel("x", fontsize=20)
ax.set_ylabel("y", fontsize=20)
plt.tick_params(axis='both', which='major', labelsize=14)
plt.savefig(fr".\plots\psi_zad3.png", dpi=300, bbox_inches="tight")
plt.close()

fig, ax = plt.subplots()
kontury = ax.contourf(x, y, u, cmap="RdYlGn", levels=80)
cbar = plt.colorbar(kontury, ax=ax)
cbar.set_label(r"$u$", fontsize=20)
cbar.ax.tick_params(labelsize=14)
ax.plot([-1, 1.5], [-0.4, -0.4], 'black', lw=2)
ax.plot([-1, 1.5], [0.4, 0.4], 'black', lw=2)
rect = patches.Rectangle((x0, y0), x1 - x0, y1 - y0,
                        linewidth=1, edgecolor='black', facecolor='black', alpha=1, zorder=10)
ax.add_patch(rect)
ax.set_xlabel("x", fontsize=20)
ax.set_ylabel("y", fontsize=20)
plt.tick_params(axis='both', which='major', labelsize=14)
plt.savefig(fr".\plots\u_zad3.png", dpi=300, bbox_inches="tight")
plt.close()

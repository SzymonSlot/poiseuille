import numpy as np
import matplotlib.pyplot as plt
import pandas as pd
import matplotlib.patches as patches

x0, y0 = -0.05, -0.4
x1, y1 = 0.05, 0.1
x = np.linspace(-100, 150, 251)/100
y = np.linspace(-40, 40, 81)/100

Q_values = [-1, -10, -100, -200, -400]

for Q in Q_values:
    psi = pd.read_csv(f".\\zad2\\psi_Q{Q}.txt", delim_whitespace=True, header=None).values
    u = pd.read_csv(f".\\zad2\\u_Q{Q}.txt", delim_whitespace=True, header=None).values
    v = pd.read_csv(f".\\zad2\\v_Q{Q}.txt", delim_whitespace=True, header=None).values

    u[:50, 95:105] = 0
    v[:50, 95:105] = 0

    # Wykres psi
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
    plt.savefig(f".\\plots\\psi_{Q}_zad2.png", dpi=300, bbox_inches="tight")
    plt.close()


    # Wykres u
    fig, ax = plt.subplots()
    kontury = ax.contourf(x, y, u, cmap="RdYlGn", levels=50)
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
    plt.savefig(f".\\plots\\u_{Q}_zad2.png", dpi=300, bbox_inches="tight")
    plt.close()

    # Wykres v
    fig, ax = plt.subplots()
    kontury = ax.contourf(x, y, v, cmap="RdYlGn", levels=50)
    cbar = plt.colorbar(kontury, ax=ax)
    cbar.set_label(r"$v$", fontsize=20)
    cbar.ax.tick_params(labelsize=14)
    ax.plot([-1, 1.5], [-0.4, -0.4], 'black', lw=2)
    ax.plot([-1, 1.5], [0.4, 0.4], 'black', lw=2)
    rect = patches.Rectangle((x0, y0), x1 - x0, y1 - y0,
                             linewidth=1, edgecolor='black', facecolor='black', alpha=1, zorder=10)
    ax.add_patch(rect)
    ax.set_xlabel("x", fontsize=20)
    ax.set_ylabel("y", fontsize=20)
    plt.tick_params(axis='both', which='major', labelsize=14)
    plt.savefig(f".\\plots\\v_{Q}_zad2.png", dpi=300, bbox_inches="tight")
    plt.close()

import numpy as np
import matplotlib.pyplot as plt
import pandas as pd

psi = pd.read_csv(".\zad1\psi.txt", delim_whitespace=True, header=None)
dzeta = pd.read_csv(".\zad1\dzeta.txt", delim_whitespace=True, header=None)
u = pd.read_csv("./zad1/u.txt", delim_whitespace=True, header=None)

y = np.linspace(-0.4, 0.4, 81)
Q=-1
mu = 1
y1=-0.4
y2=0.4
psi0 = Q/(2*mu)*(y**3/3-y**2/2*(y1+y2)+y1*y2*y)
x07 = int(0.7/0.01+100)
dzeta0 = Q/(2*mu)*(2*y-y1-y2)

plt.scatter(y[::2], psi[100][::2], label="Relaksacja", s=14, color = 'red', zorder=1)
plt.plot(y, psi0, label="Analityczne", lw=3, zorder=0, color="blue")
plt.grid(True)
plt.xlabel("y", fontsize=20)
plt.ylabel(r"$\psi(0,y)$", fontsize=20)
plt.legend(loc="upper left", fontsize=14)
plt.tick_params(axis='both', which='major', labelsize=14)
plt.savefig(".\plots\psi0.png", dpi=300, bbox_inches="tight")
plt.close()

plt.scatter(y[::2], psi[x07][::2], label="Relaksacja", s=14, color = 'red', zorder=1)
plt.plot(y, psi0, label="Analityczne", lw=3, zorder=0, color="blue")
plt.grid(True)
plt.xlabel("y", fontsize=20)
plt.ylabel(r"$\psi(0.7,y)$", fontsize=20)
plt.legend(loc="upper left", fontsize=14)
plt.tick_params(axis='both', which='major', labelsize=14)
plt.savefig(".\plots\psi07.png", dpi=300, bbox_inches="tight")
plt.close()

plt.scatter(y[::2], dzeta[100][::2], label="Relaksacja", s=14, color = 'red', zorder=1)
plt.plot(y, dzeta0, label="Analityczne", lw=3, zorder=0, color="blue")
plt.grid(True)
plt.xlabel("y", fontsize=20)
plt.ylabel(r"$\zeta(0,y)$", fontsize=20)
plt.legend(loc="upper right", fontsize=14)
plt.tick_params(axis='both', which='major', labelsize=14)
plt.savefig(".\plots\dzeta0.png", dpi=300, bbox_inches="tight")
plt.close()

plt.scatter(y[::2], dzeta[x07][::2], label="Relaksacja", s=14, color = 'red', zorder=1)
plt.plot(y, dzeta0, label="Analityczne", lw=3, zorder=0, color="blue")
plt.grid(True)
plt.xlabel("y", fontsize=20)
plt.ylabel(r"$\zeta(0.7,y)$", fontsize=20)
plt.legend(loc="upper right", fontsize=14)
plt.tick_params(axis='both', which='major', labelsize=14)
plt.savefig(".\plots\dzeta07.png", dpi=300, bbox_inches="tight")
plt.close()

uy = Q/(2*mu)*(y-y1)*(y-y2)
plt.scatter(y, u[100], label="Relaksacja", s=14, color = 'red', zorder=1)
plt.plot(y, uy, label="Analityczne", lw=3, zorder=0, color="blue")
plt.grid(True)
plt.ylabel("u(0,y)", fontsize=20)
plt.xlabel("y", fontsize=20)
plt.legend(loc="upper right", fontsize=14)
plt.tick_params(axis='both', which='major', labelsize=14)
plt.savefig(".\plots\i.png", dpi=300, bbox_inches="tight")
plt.close()
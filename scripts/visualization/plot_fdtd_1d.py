# %%
from pathlib import Path
import json
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from IPython.display import HTML, display
from matplotlib.animation import FuncAnimation

plt.rcParams['animation.embed_limit'] = 100.0
plt.rcParams['mathtext.fontset'] = 'cm'
plt.rcParams['font.family'] = 'serif'
plt.rcParams['axes.formatter.use_mathtext'] = True

ROOT_DIR = Path(__file__).resolve().parents[2]
CSV_PATH = ROOT_DIR / "output" / "output.csv"
JSON_PATH = ROOT_DIR / "configs" / "setup.json"
MP4_PATH = ROOT_DIR / "output" / "wave.mp4"

try:
    with open(JSON_PATH, 'r') as f:
        config = json.load(f)
    data = pd.read_csv(CSV_PATH, header=None)
except FileNotFoundError:
    print('Files not found')
    exit()

dx = config["settings"]["dx"]
buffer_um = config["settings"]["buffer_um"]
domain_length = config["settings"]["domain_length"]
structures = config["structures"]
epsr_map = {m["name"]: m["eps_r"] for m in config["materials"]}
color_map = {
    "SiO2": "lightblue",
}

buffer_idx = int(round(buffer_um / dx))
domain_idx = int(round(domain_length / dx))

VIEW_SIZE = domain_idx
DISPLAY_START = buffer_idx
DISPLAY_END = buffer_idx + domain_idx

ex_all = data.iloc[0::2, DISPLAY_START:DISPLAY_END].values
hy_all = data.iloc[1::2, DISPLAY_START:DISPLAY_END].values

def get_limit(arr, default):
    m = np.max(np.abs(arr))
    return m * 1.1 if m > 0 else default

ex_limit = get_limit(ex_all, 1.0)
hy_limit = get_limit(hy_all, 0.005)

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 8))

line1, = ax1.plot([], [], lw=2, color="blue")
line2, = ax2.plot([], [], lw=2, color="red")

x_axis_um = np.linspace(0, domain_length, VIEW_SIZE)

def plot_structures(ax):
    plotted_labels = set()
    for s in structures:
        start = s["start_um"]
        end = s["end_um"]
        material = s["material"]
        eps_r = epsr_map.get(material, 1.0)

        label_text = rf"{material} ($\varepsilon_r$ = {eps_r})"
        current_label = label_text if label_text not in plotted_labels else None
        color = color_map.get(material, "none")
        ax.axvspan(start, end, color=color, alpha=0.3, label=current_label)

        if current_label:
            plotted_labels.add(current_label)

for ax, limit in zip([ax1, ax2], [ex_limit, hy_limit]):
    ax.set_xlim(0, domain_length)
    ax.set_ylim(-limit, limit)
    ax.grid(True, which='both', linestyle='--', alpha=0.6)
    plot_structures(ax)
    ax.legend(loc='upper right', fontsize=9)

ax1.set_ylabel(rf'$E_x$ [V/m]')
ax2.set_ylabel(rf'$H_y$ [A/m]')
ax2.set_xlabel(rf'Position [um]', fontsize=11)

def init():
    line1.set_data([], [])
    line2.set_data([], [])
    return line1, line2

def update(frame):
    line1.set_data(x_axis_um, ex_all[frame, :])
    line2.set_data(x_axis_um, hy_all[frame, :])
    ax1.set_title(f"FDTD Simulation - Time Step: {frame * config['settings']['save_interval']}")
    return line1, line2

ani = FuncAnimation(fig, update, frames=ex_all.shape[0],
                    init_func=init, blit=True, interval=30, repeat=False)

display(HTML(ani.to_jshtml()))
plt.close(fig)

try:
    ani.save(MP4_PATH, writer='ffmpeg', fps=60)
    print(f"MP4 File saved to {MP4_PATH}")
except Exception as e:
    print(f"ERROR: {e}")

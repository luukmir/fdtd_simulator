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

buffer = config["settings"]["buffer"]
structures = config["structures"]
epsr_map = {m["name"]: m["eps_r"] for m in config["materials"]}
color_map = {
    "SiO2": "gray",
    "Si": "lightblue",
}

VIEW_SIZE = 200
DISPLAY_START = buffer
DISPLAY_END = buffer + VIEW_SIZE

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 8))

line1, = ax1.plot([], [], lw=2, color="blue")
line2, = ax2.plot([], [], lw=2, color="red")

nx = data.shape[1]


def plot_structures(ax):
    plotted_labels = set()

    for s in structures:
        start = s["start"]
        end = s["end"]
        material = s["material"]
        eps_r = epsr_map.get(material, 1.0)

        label_text = rf"{material} ($\varepsilon_r$ = {eps_r})"
        current_label = label_text if label_text not in plotted_labels else None
        color = color_map.get(material, "none")
        ax.axvspan(start, end, color=color, alpha=0.3, label=current_label)

        if current_label:
            plotted_labels.add(current_label)

for ax in [ax1, ax2]:
    ax.set_xlim(0, VIEW_SIZE)
    ax.grid(True, which='both', linestyle='--', alpha=0.6)
    plot_structures(ax)
    ax.legend()

ax1.set_ylabel('Ex [V/m]')
ax1.set_ylim(-2.0, 2.0)
ax2.set_ylabel('Hy [A/m]')
ax2.set_ylim(-0.005, 0.005)
ax2.set_xlabel('Grid Index')

def init():
    line1.set_data([], [])
    line2.set_data([], [])
    return line1, line2


def update(frame):
    ex_data = data.iloc[frame * 2, DISPLAY_START:DISPLAY_END].values
    hy_data = data.iloc[frame * 2 + 1, DISPLAY_START:DISPLAY_END].values
    x_data = np.linspace(0, VIEW_SIZE, len(ex_data))

    line1.set_data(x_data, ex_data)
    line2.set_data(x_data, hy_data)

    ax1.set_title(f"FDTD Simulation - Time Step: {frame}")
    return line1, line2

ani = FuncAnimation(fig, update, frames=len(data)//2, init_func=init, blit=True, interval=20, repeat=False)

display(HTML(ani.to_jshtml()))
plt.close(fig)

try:
    ani.save(MP4_PATH,
             writer='ffmpeg',
             fps=60,
             bitrate=2500,
             extra_args=['-vcodec', 'libx264', '-pix_fmt', 'yuv420p'])
    print(f"MP4 File saved to {MP4_PATH}")
except Exception as e:
    print(f"ERROR OCCURED: {e}")

# %%

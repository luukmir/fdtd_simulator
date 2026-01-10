# %%
from pathlib import Path
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from IPython.display import HTML, display
from matplotlib.animation import FuncAnimation

plt.rcParams['animation.embed_limit'] = 100.0

ROOT_DIR = Path(__file__).resolve().parents[2]
csv_path = ROOT_DIR / "output" / "output.csv"
mp4_path = ROOT_DIR / "output" / "wave.mp4"

try:
    data = pd.read_csv(csv_path, header=None)
except FileNotFoundError:
    print('output.csv not found')
    exit()

fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 8))

line1, = ax1.plot([], [], lw=2, color="blue")
line2, = ax2.plot([], [], lw=2, color="red")

nx = data.shape[1]
buffer = 25
view_size = 200
display_start = buffer
display_end = buffer + view_size

for ax in [ax1, ax2]:
    ax.set_xlim(0, view_size)
    ax.grid(True, which='both', linestyle='--', alpha=0.6)
    ax.axvspan(50, 75, color='gray', alpha=0.2, label='SiO2_1')
    ax.axvspan(75, 125, color='lightgray', alpha=0.2, label='Si')
    ax.axvspan(125, 150, color='gray', alpha=0.2, label='SiO2_2')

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
    ex_data = data.iloc[frame * 2, display_start:display_end].values
    hy_data = data.iloc[frame * 2 + 1, display_start:display_end].values
    x_data = np.linspace(0, view_size, len(ex_data))

    line1.set_data(x_data, ex_data)
    line2.set_data(x_data, hy_data)

    ax1.set_title(f"FDTD Simulation - Time Step: {frame}")
    return line1, line2

ani = FuncAnimation(fig, update, frames=len(data)//2, init_func=init, blit=True, interval=20, repeat=False)

display(HTML(ani.to_jshtml()))
plt.close(fig)

# try:
#     ani.save(mp4_path,
#              writer='ffmpeg',
#              fps=60,
#              bitrate=2500,
#              extra_args=['-vcodec', 'libx264', '-pix_fmt', 'yuv420p'])
#     print(f"MP4 File saved to {mp4_path}")
# except Exception as e:
#     print(f"ERROR OCCURED: {e}")

# %%

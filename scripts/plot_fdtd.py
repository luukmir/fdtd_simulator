# %%
from pathlib import Path
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt
from matplotlib.animation import FuncAnimation
plt.rcParams['animation.embed_limit'] = 50.0

script_dir = Path(__file__).parent
csv_path = script_dir.parent / "output" / "output.csv"
mp4_path = script_dir.parent / "output" / "wave.mp4"

try:
    df = pd.read_csv(csv_path, header=None)
except FileNotFoundError:
    print('output.csv not found')
    exit()

fig, ax = plt.subplots(figsize=(10, 5))
line, = ax.plot([], [], lw=2, color="blue")

ax.set_xlim(0, df.shape[1])
ax.set_ylim(-2.0, 2.0)
ax.set_xlabel('Grid Index')
ax.set_ylabel('Electric Field Ex')
ax.grid(True, linestyle='--', alpha=0.6)

ax.axvspan(75, 125, color='gray', alpha=0.3, label='SiO2')

def init():
    line.set_data([], [])
    return line,

def update(frame):
    y_data = df.iloc[frame]
    x_data = np.arange(len(y_data))
    line.set_data(x_data, y_data)

    ax.set_title(f"FDTD Simulation - Time Step: {frame}")
    return line,

ani = FuncAnimation(fig, update, frames=len(df), init_func=init, blit=True, interval=20, repeat=False)

from IPython.display import HTML, display
display(HTML(ani.to_jshtml()))
plt.close(fig)

try:
    ani.save(mp4_path,
             writer='ffmpeg',
             fps=60,
             bitrate=2500,
             extra_args=['-vcodec', 'libx264', '-pix_fmt', 'yuv420p'])
    print("MP4 File saved to wave.mp4")
except Exception as e:
    print(f"ERROR OCCURED: {e}")

# %%

#%%
import pandas as pd
import matplotlib.pyplot as plt
from mpl_toolkits.mplot3d import Axes3D
import numpy as np

# 1. Load the data
try:
    df = pd.read_csv('B4_task_results.csv')
except FileNotFoundError:
    print("Error: 'B4_task_results.csv' not found. Run your C++ solver first!")
    exit()

# 2. Reshape for the 10x10 grid
# Your CSV has 100 rows, so we reshape into a 10x10 matrix
grid_size = 10
X = df['x'].values.reshape(grid_size, grid_size)
Y = df['y'].values.reshape(grid_size, grid_size)
Phi = df['phi'].values.reshape(grid_size, grid_size)

# 3. Create the Visualization
fig = plt.figure(figsize=(14, 6))

# --- Left Subplot: 2D Contour ---
ax1 = fig.add_subplot(1, 2, 1)
contour = ax1.contourf(X, Y, Phi, cmap='viridis', levels=20)
fig.colorbar(contour, ax=ax1, label='Potential (Phi)')
ax1.set_title('2D Potential Field')
ax1.set_xlabel('X coordinate')
ax1.set_ylabel('Y coordinate')

# --- Right Subplot: 3D Surface ---
ax2 = fig.add_subplot(1, 2, 2, projection='3d')
surface = ax2.plot_surface(X, Y, Phi, cmap='magma', edgecolor='none', antialiased=True)
fig.colorbar(surface, ax=ax2, shrink=0.5, aspect=5, label='Phi')
ax2.set_title('3D Potential Surface')
ax2.set_xlabel('X')
ax2.set_ylabel('Y')
ax2.set_zlabel('Phi')

# Adjust layout and show
plt.tight_layout()
plt.savefig("fem_visualization.png", dpi=300)
print("Graph saved as fem_visualization.png")
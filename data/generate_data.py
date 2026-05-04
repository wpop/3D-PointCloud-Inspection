import numpy as np

def save_ply(filename, points):
    with open(filename, 'w') as f:
        f.write("ply\nformat ascii 1.0\n")
        f.write(f"element vertex {len(points)}\n")
        f.write("property float x\nproperty float y\nproperty float z\n")
        f.write("end_header\n")
        for p in points:
            f.write(f"{p[0]} {p[1]} {p[2]}\n")


# === Reference (идеальная плоскость) ===
# English: A perfect plane with points spaced at 1 cm intervals, covering a 1 m x 1 m area.
grid_size = 100
spacing = 0.01

reference = []
for i in range(grid_size):
    for j in range(grid_size):
        x = i * spacing
        y = j * spacing
        z = 0.0
        reference.append([x, y, z])

reference = np.array(reference)
save_ply("reference.ply", reference)


# A scan of the same area, but with added noise and some defects (bumps) to simulate real-world scanning imperfections.
scan = reference.copy()

# Add small random noise to simulate scanning imperfections.
noise = np.random.normal(0, 0.001, scan.shape)
scan += noise

# Add some bumps to simulate defects in the scan. We randomly select 5 points and create a small bump around them.
for _ in range(5):
    cx = np.random.uniform(0, grid_size * spacing)
    cy = np.random.uniform(0, grid_size * spacing)

    for i in range(len(scan)):
        dx = scan[i][0] - cx
        dy = scan[i][1] - cy
        dist = np.sqrt(dx*dx + dy*dy)

        if dist < 0.05:
            scan[i][2] += 0.02 * np.exp(-dist * 20)

save_ply("scan.ply", scan)

print("Generated reference.ply and scan.ply")

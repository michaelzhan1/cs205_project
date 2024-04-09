import numpy as np
import matplotlib.pyplot as plt

# Define the endpoints of the first line
x1_start = 10**-6
x1_end = 9.333
y1_end = 1075.2

# Calculate the y-coordinate of the starting point of the first line
y1_start = y1_end - (x1_end - x1_start)

# Define the endpoints of the second line
x2_start = x1_end
x2_end = 50
y2 = 1075.2

# Generate x values for the first line
x1 = np.linspace(x1_start, x1_end, 100)

# Generate x values for the second line
x2 = np.linspace(x2_start, x2_end, 100)

# Plot the lines
plt.figure()
plt.loglog()

plt.loglog([x1_start, x1_end], [y1_start, y1_end])
plt.loglog([x2_start, x2_end], [y2, y2])

plt.xlabel('Op Intensity (Int Ops/Byte)')
plt.ylabel('Performance (Int GOps/Sec)')
plt.ylim(0.0001, 10000)
plt.title('Roofline')
plt.grid(True)
plt.savefig("Roofline.png")

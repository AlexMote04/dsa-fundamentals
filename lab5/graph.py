import subprocess
import time
import matplotlib.pyplot as plt
import numpy as np
import csv

# Paths
input_path = "./data/experiment/"
binary = "./c/bnb"
csv_output_path = "./execution_times.csv"  # Path to output CSV file

# Parameters
num_files = 41
max_time = 40  # Time limit in seconds

# Store results
execution_times = []

for i in range(num_files):
    file_path = f"{input_path}{i}.txt"
    print(f"Running {binary} with {file_path}")

    try:
        start_time = time.perf_counter()

        # Run the binary with the file, capture output, and enforce timeout
        subprocess.run([binary, file_path], timeout=max_time, check=True, \
                       stdout=subprocess.PIPE, stderr=subprocess.PIPE)

        end_time = time.perf_counter()
        elapsed_time = end_time - start_time

        print(f"Completed {file_path} in {elapsed_time:.2f} seconds")

        execution_times.append(elapsed_time)

    except subprocess.TimeoutExpired:
        print(f"Timeout: {file_path} exceeded {max_time} seconds")
        execution_times.append(max_time)

    except subprocess.CalledProcessError as e:
        print(f"Error: {file_path} failed to execute. {e}")
        execution_times.append(None)

# Write raw data to CSV
with open(csv_output_path, mode='w', newline='') as file:
    writer = csv.writer(file)
    writer.writerow(["File Number", "Execution Time (s)"])  # Header
    for i, exec_time in enumerate(execution_times):
        writer.writerow([i, f"{exec_time:.3f}"])

# Prepare data for best fit line
x = np.arange(num_files)
y = np.array([t if t is not None else max_time for t in execution_times])

# Calculate best fit line
coefficients = np.polyfit(x, y, 1)
fit_line = np.poly1d(coefficients)

# Plotting the results
plt.figure(figsize=(10, 6))
plt.plot(x, execution_times, marker='o', label='Execution Time')
plt.plot(x, fit_line(x), linestyle='-', color='orange', label='Best Fit Line')
plt.axhline(y=max_time, color='r', linestyle='--', label=f'Timeout ({max_time}s)')
plt.title("Execution Time of ./c/bnb on Input Files")
plt.xlabel("File Number (n.txt)")
plt.ylabel("Execution Time (s)")
plt.legend()
plt.grid(True)

# Add slope and intercept text to the graph
slope = coefficients[0]
intercept = coefficients[1]
plt.text(0.5, 35, f'Slope: {slope:.2f}\nIntercept: {intercept:.2f}', 
         fontsize=12, bbox=dict(facecolor='white', alpha=0.7))

plt.show()

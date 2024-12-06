import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

def create_plt(file_path, title, fit_type='linear'):
    # Read the CSV File
    data = pd.read_csv(file_path, header=None, names=['QuerySize', 'Runtime'], skiprows=1)

    # Extract Data
    query_sizes = data['QuerySize'].iloc[1:]
    runtimes = data['Runtime']

    query_sizes /= 100000

    runtimes *= 1000  # Get time in milliseconds

    # Get time to initialize dictionary
    setup_time = runtimes[0]
    find_times = runtimes.iloc[1:] - setup_time

    # Compute times per insertion
    times_per_find = find_times / query_sizes

    # Plot the Data
    plt.scatter(query_sizes, times_per_find, label='Observed Data', color='blue')

    # Compute Line of Best Fit Based on Fit Type
    if fit_type == 'linear':
        # Linear fit: degree 1 polynomial
        coefficients = np.polyfit(query_sizes, times_per_find, 1)
        best_fit_line = np.poly1d(coefficients)
        # Generate predicted values for plotting the line
        predicted_times_per_insertion = best_fit_line(query_sizes)
        equation_text = f"Linear Fit:\nSlope: {coefficients[0]:.4f}\nIntercept: {coefficients[1]:.4f}"
    elif fit_type == 'log':
        # Logarithmic fit: fit log(size) to times
        log_sizes = np.log(query_sizes)
        coefficients = np.polyfit(log_sizes, times_per_find, 1)
        best_fit_line = np.poly1d(coefficients)
        # Generate predicted values for plotting the line
        predicted_times_per_insertion = best_fit_line(log_sizes)
        equation_text = f"Log Fit:\nSlope: {coefficients[0]:.4f}\nIntercept: {coefficients[1]:.4f}"
    else:
        raise ValueError("Unsupported fit_type. Choose 'linear' or 'log'.")

    # Plot the Line of Best Fit
    plt.plot(query_sizes, predicted_times_per_insertion, label='Line of Best Fit', color='red')

    # Customize the Plot
    plt.title(title)
    plt.xlabel('Query Size (100k)')
    plt.ylabel('Runtime per Find (milliseconds)')
    plt.legend()
    plt.grid(True)

    # Adjust Y-axis to make the data clearer
    plt.ylim(0, max(times_per_find) * 2)

    # Display equation parameters on the plot
    plt.text(1, max(times_per_find), equation_text, fontsize=10, color="black")

    # Display the Plot
    plt.show()

create_plt('../hashset_find_results/100000/hashset_find_results.csv', 'Average Find Time for Hashset - 100k ', fit_type='linear')
create_plt('../hashset_find_results/1000000/hashset_find_results.csv', 'Average Find Time for Hashset - 1 million ', fit_type='linear')
create_plt('../bstree_find_results/100000/bstree_find_results.csv', 'Average Find Time for BSTree - 100k', fit_type='linear')
create_plt('../bstree_find_results/1000000/bstree_find_results.csv', 'Average Find Time for BSTree - 1 million', fit_type='linear')

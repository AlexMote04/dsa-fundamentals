import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

def create_plt(file_path, title, fit_type='linear'):
    # Step 1: Read the CSV File
    data = pd.read_csv(file_path, header=None, names=['Size', 'Runtime'])

    # Step 2: Extract Data
    sizes = data['Size']
    runtimes = data['Runtime']

    runtimes *= 1000  # Get time in milliseconds

    # Step 2.1: Compute times per insertion
    times_per_insertion = [runtimes[i] / sizes[i] for i in range(len(sizes))]

    # Step 3: Adjust sizes for display
    adjusted_sizes = sizes / 100000

    # Step 4: Plot the Data
    plt.scatter(adjusted_sizes, times_per_insertion, label='Observed Data', color='blue')

    # Step 5: Compute Line of Best Fit Based on Fit Type
    if fit_type == 'linear':
        # Linear fit: degree 1 polynomial
        coefficients = np.polyfit(adjusted_sizes, times_per_insertion, 1)
        best_fit_line = np.poly1d(coefficients)
        # Generate predicted values for plotting the line
        predicted_times_per_insertion = best_fit_line(adjusted_sizes)
        equation_text = f"Linear Fit:\nSlope: {coefficients[0]:.4f}\nIntercept: {coefficients[1]:.4f}"
    elif fit_type == 'log':
        # Logarithmic fit: fit log(size) to times
        log_sizes = np.log(adjusted_sizes)
        coefficients = np.polyfit(log_sizes, times_per_insertion, 1)
        best_fit_line = np.poly1d(coefficients)
        # Generate predicted values for plotting the line
        predicted_times_per_insertion = best_fit_line(log_sizes)
        equation_text = f"Log Fit:\nSlope: {coefficients[0]:.4f}\nIntercept: {coefficients[1]:.4f}"
    else:
        raise ValueError("Unsupported fit_type. Choose 'linear' or 'log'.")

    # Step 6: Plot the Line of Best Fit
    plt.plot(adjusted_sizes, predicted_times_per_insertion, label='Line of Best Fit', color='red')

    # Step 7: Customize the Plot
    plt.title(title)
    plt.xlabel('Dictionary Size (100k words)')
    plt.ylabel('Runtime per Insertion (milliseconds)')
    plt.legend()
    plt.grid(True)

    # Step 8: Adjust Y-axis to make the data clearer
    plt.ylim(0, max(times_per_insertion) * 2)

    # Display equation parameters on the plot
    plt.text(1, max(times_per_insertion), equation_text, fontsize=10, color="black")

    # Step 9: Display the Plot
    plt.show()

create_plt('../hashset_insert_results/hashset_insert_results.csv', 'Average Insertion Time for Hashset', fit_type='linear')
create_plt('../bstree_insert_results/bstree_insert_results.csv', 'Average Insertion Time for BSTree', fit_type='log')

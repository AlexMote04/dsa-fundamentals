#!/bin/bash

# Define dictionary sizes and query size multipliers
dict_sizes=(100000 1000000)
query_multipliers=(0 0.1 0.5 1 2 3 4 5 6)


# Main loop for dictionary sizes
for dict_size in "${dict_sizes[@]}"; do
    # Ensure results directory exists
    mkdir -p ../hashset_find_results/$dict_size

    results_file="../hashset_find_results/$dict_size/hashset_find_results.csv"
    rm -f "$results_file"
    echo "Query_Size,Total_CPU_Time" > "$results_file"  # Add header to the CSV file

    # Loop through query size multipliers
    for multiplier in "${query_multipliers[@]}"; do
        # Calculate query size
        query_size=$(awk "BEGIN {print int($dict_size * $multiplier)}")

        # Define the file paths
        dict_file="../dict_${dict_size}/query_${query_size}/dict"
        query_file="../dict_${dict_size}/query_${query_size}/query"

        # Ensure the files exist
        if [[ ! -f $dict_file || ! -f $query_file ]]; then
            echo "Warning: Skipping missing files for dict_size=$dict_size, query_size=$query_size"
            continue
        fi

        # Initialize total runtime
        total_runtime=0

        # Run the program multiple times to calculate the average
        for count in {1..5}; do
            # Measure execution time (user + sys) and extract the times
            cpu_times=$( (time -p ../../c/speller_hashset -d "$dict_file" "$query_file") 2>&1 | grep -E "user|sys" | awk '{print $2}' )

            # Accumulate total CPU time
            for time in $cpu_times; do
                total_runtime=$(echo "$total_runtime + $time" | bc)
            done
        done

        # Compute average total runtime
        average_runtime=$(echo "scale=3; $total_runtime / 5" | bc)

        # Log results
        echo "$query_size,$average_runtime" >> "$results_file"

        echo "Processed: Dict_Size=$dict_size, Query_Size=$query_size, Avg_CPU_Time=$average_runtime"
    done
done

echo "Results saved to $results_file"

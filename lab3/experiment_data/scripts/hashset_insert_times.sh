#!/bin/bash

# Define sizes for dictionaries
SIZES=(100000 200000 400000 600000 800000 1000000 2000000 4000000 6000000 8000000 10000000)

# Remove old results
rm -f ../hashset_insert_results/insertion_times.dat
rm -f ../hashset_insert_results/insertion_times.csv

# Ensure results directory exists
mkdir -p ../hashset_insert_results

# Main loop
for SIZE in "${SIZES[@]}"; do
    RUNTIME=0
    for COUNT in {1..5}; do
        # Measure execution time
        ALL_TIME=$( (time -p ../../c/speller_bstree -d ../dict_${SIZE}/dict ../dict_${SIZE}/query) 2>&1 | grep -E "user|sys" | awk '{print $2}' )
        
        # Accumulate runtime
        for i in $ALL_TIME; do
            RUNTIME=$(echo "$RUNTIME + $i" | bc)
        done
    done

    # Compute average runtime
    AVERAGE_RUNTIME=$(echo "scale=3; $RUNTIME / 5" | bc)

    # Log results
    echo "$SIZE $AVERAGE_RUNTIME" >> ../hashset_insert_results/insertion_times.dat
    echo "$SIZE,$AVERAGE_RUNTIME" >> ../hashset_insert_results/insertion_times.csv
done

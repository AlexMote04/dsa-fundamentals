#!/bin/bash

# Define dictionary sizes and query size multipliers
dict_sizes=(100000 1000000)
query_multipliers=(0 0.1 0.5 1 2 3 4 5 6)

# Iterate through dictionary sizes
for dict_size in "${dict_sizes[@]}"; do
    # rm -f ../dict_"$dict_size" # Remove old data

    # Create a folder for the current dictionary size
    dict_folder="../dict_$dict_size"
    mkdir -p "$dict_folder"

    # Iterate through query size multipliers
    for multiplier in "${query_multipliers[@]}"; do
        # Calculate the query size
        query_size=$(awk "BEGIN {print int($dict_size * $multiplier)}")

        # Create a subfolder for the current query size
        query_folder="$dict_folder/query_$query_size"
        mkdir -p "$query_folder"

        # Run generate.py and output the files into the appropriate folders
        python3 generate.py none "$query_folder/dict" "$query_folder/query" $dict_size $query_size none 10

        echo "Generated dict and query for dict_size=$dict_size and query_size=$query_size in $query_folder"
    done
done

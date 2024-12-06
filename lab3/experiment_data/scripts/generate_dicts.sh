#!/bin/bash

# Define dictionary sizes and query size multipliers
dict_sizes=(100000 200000 400000 600000 800000 1000000 2000000 4000000 6000000 8000000 10000000)

# Iterate through dictionary sizes
for dict_size in "${dict_sizes[@]}"; do
    rm -f ../dict_"$dict_size" # Remove old data

    # Create a folder for the current dictionary size
    dict_folder="../dict_$dict_size"
    mkdir -p "$dict_folder"

    # Run generate.py and output the files into the appropriate folders
    python3 generate.py none "$dict_folder/dict" "$dict_folder/query" $dict_size 0 none 0

    echo "Generated dict and query for dict_size=$dict_size and query_size=0"
done

#!/bin/bash
gcc -std=c89 -O0 -fopenmp sort.c -o sort_O0
gcc -std=c89 -O1 -fopenmp sort.c -o sort_O1
gcc -std=c89 -O2 -fopenmp sort.c -o sort_O2
gcc -std=c89 -O3 -fopenmp sort.c -o sort_O3
gcc -std=c89 -Ofast -fopenmp sort.c -o sort_Ofast

echo "algorithm,optimization,size,sorted,time,memory" > results.csv

for opt in O0 O1 O2 O3 Ofast; do
    echo "Running $opt tests..."
    OPT_LEVEL=$opt ./sort_$opt
done

python3 visualize.py
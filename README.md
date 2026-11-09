# CSCI 3110 - Group Project
## Overview
This project was developed for CSCI 3110: Algorithms and Data Structures. The program processes U.S. public school records using 2 data structures as required by the semester project. The goal is to evaluate performance and scalability when working with large datasets of varying sizes.

## Team Members
* Member 1: Angely Medina
* Member 2: Ben Huggett
* Member 3: Cole Puckett
* Member 4: Elise Navarrete

## Dataset
The data used in this project comes from a public dataset of U.S. public school locations (2024-2025).
3 subsets are used:
* 10,000 records
* 50,000 records
* 100,000 records

## Files
* main.cpp - Main driver program
* implementation1.cpp - Sorted vector implementation (binary search)
* implementation1.h - Function declarations for implementation1.cpp
* implementation2.cpp - Hash map implementation (unordered_map)
* implementation2.h - Function declarations for implementation2.cpp
* helpers.cpp - Input and output helpers shared by both implementations
* helpers.h - Function declarations for helpers.cpp
* schoolRec.h - Definitions and declarations related to school records

## Compilation
Compile the program using:
```
g++ main.cpp implementation1.cpp implementation2.cpp helpers.cpp
```

## Running the Program
Run the executable with:
```
./a.exe
```
If your system creates a.out instead of a.exe, run:
```
./a.out
```

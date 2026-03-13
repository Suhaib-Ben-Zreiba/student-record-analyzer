# Student Record Analyzer and Validator

## What this project does
This program reads student records from a text file, validates the input, stores valid records, and generates summary information.

## Features
- Parses records in the format: ID,Name,Score
- Skips malformed or invalid lines
- Prints valid records
- Computes average, highest, and lowest scores
- Searches for a student by ID
- Sorts records by score
- Exports cleaned records to a new file

## Why I built it
I wanted a project that used C in a practical way instead of just implementing isolated concepts. This project helped me practice file I/O, structs, pointers, dynamic memory handling, validation, and modular program structure.

## How to run
Using GCC:
gcc main.c record.c -o analyzer
.\analyzer

## Example input
101,Ali,85
102,Sara,92
103,Omar,78

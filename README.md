# Forbes Billionaires — C Data Management System

Collaborative Programming II academic project (University of the Peloponnese, 2024).

**Authors:** Melina Vandorou and Adamantia Kaskantami.

A console application for importing, managing, searching and exporting records using a circular doubly linked list.

## Features
- CSV import and text export
- Record insertion and deletion
- Case-insensitive name, location and profession searches
- Wealth, date and time filtering
- Aggregation of recorded wealth
- Dynamic memory allocation

## Documentation
- [English Report](Forbes_Project_Report_EN.pdf)
- [Greek Report](Forbes_Project_Report_GR.pdf)
- [Source Code](Forbes.c)
- [Fictional Sample Dataset](sample_billionaires.csv)

## How to Run
```sh
gcc -std=c11 -Wall -Wextra Forbes.c -o forbes
./forbes
```

Run the following commands individually in the console:
```text
load 3 sample_billionaires.csv
findN Morgan
findC Paris
findS Technology
sum
print+ 10
save export.txt
exit
```

The sample contains three fictional records. The original coursework dataset is not included in this package; use a compatible semicolon-delimited CSV for other local tests. Generated identifiers are simulated.

## Project Status
The supplied C implementation compiled with warnings, and basic local tests covered selected load, search, aggregation, filter, export and deletion cases. Input validation, empty-list handling, repeated aggregation/search state and memory cleanup need improvement before public interactive deployment. Export writes a text report rather than a re-importable CSV.

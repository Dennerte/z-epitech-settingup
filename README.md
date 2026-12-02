# Setting Up

A C program that finds the largest square without obstacles in a grid. It reads a map, uses dynamic programming to compute the largest square that can end at each cell, and marks the selected square in the output.

Completed as part of the Epitech Barcelona minor.

## Techniques covered

- Dynamic programming to find the largest obstacle-free square in a grid.
- Map parsing, grid traversal, and marking the selected square in the output.

## Build and run

From the repository root in a Linux shell, with Make and Clang installed:

```sh
make
printf '3\n...\n.o.\n...\n' > board.txt
./setting_up board.txt
```

The first line is the row count. The grid uses `.` for open cells and `o` for obstacles.

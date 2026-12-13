# CPU Scheduling Policies - Lab 6

## Description

This project implements and simulates eight CPU scheduling algorithms:

1. First Come First Serve (FCFS)
2. Round Robin (RR)
3. Shortest Process Next (SPN)
4. Shortest Remaining Time (SRT)
5. Highest Response Ratio Next (HRRN)
6. Feedback (FB-1)
7. Feedback (FB-2i)
8. Aging

The program supports two output modes:

- **Trace:** Displays the execution timeline of each process.
- **Stats:** Displays scheduling statistics for each process.

## Requirements

- C++ compiler (g++)
- GNU Make
- C++17 support

## Compilation

Open a terminal in the project directory and run:

```bash
make
```

This compiles `main-hand.cpp` and generates an executable named `lab6`.

To remove the generated executable:

```bash
make clean
```

## Running the Program

The program reads its input from standard input.

To run it using an input file:

```bash
./lab6 < input.txt
```

The first input line specifies the output mode (`trace` or `stats`).

The second line specifies the scheduling algorithms and their parameters.

The third line specifies the last simulation instant.

The fourth line specifies the number of processes.

The remaining lines contain the process information.

## Example

```bash
./lab6 < 01a-input.txt
```

## Output

- Trace mode displays `*` for the process running on the CPU and `.` for a process waiting in the ready queue.
- Stats mode displays scheduling statistics.

## Authors

Student IDs: 9676, 9684

# CC373 - Operating Systems Lab 6

## Files
- `main.cpp`: C++ implementation of the eight CPU scheduling policies.
- `Makefile`: builds the required executable named `lab6`.

## Compile
Run in this directory:

```bash
make
```

## Run
The program reads its input from standard input. For example:

```bash
./lab6 < 01a-input.txt
```

Or:

```bash
cat 01a-input.txt | ./lab6
```

The first input line selects `trace` or `stats`. The program supports FCFS, RR, SPN, SRT, HRRN, FB-1, FB-2i, and Aging.

## Clean
```bash
make clean
```

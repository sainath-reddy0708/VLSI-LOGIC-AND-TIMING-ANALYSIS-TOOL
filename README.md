
# VLSI Logic and Timing Analysis Tool

## Description

VLSI Logic and Timing Analysis Tool is a C++ based application designed to evaluate digital logic circuits and analyze their timing behavior. It calculates gate delays, signal arrival times, timing slack, and critical paths. The project helps ECE students understand VLSI circuit performance, logic propagation, and basic static timing analysis concepts.

## Features

- Digital logic gate simulation.
- Gate delay calculation.
- Signal arrival time analysis.
- Required time calculation.
- Timing slack analysis.
- Critical endpoint identification.
- Basic static timing analysis.

## Technologies Used

- Programming Language: C++
- Concepts: Digital Logic Design, VLSI, Static Timing Analysis
- Data Structures: Vectors, Structures, Hash Maps
- Compiler: GCC / G++
- Build Tool: GNU Make

## Supported Logic Gates

- AND
- OR
- NOT
- NAND
- NOR
- XOR
- XNOR

## Working Principle

Refer to [Working Principle](docs/working_principle.md).

## Repository Structure

VLSI-Logic-and-Timing-Analysis-Tool/
│
├── src/
│   ├── main.cpp
│   ├── algorithm.cpp
│   └── utilities.cpp
│
├── include/
│   └── project.h
│
├── tests/
│   └── test.cpp
│
├── data/
│   ├── sample_input.txt
│   └── sample_output.txt
│
├── docs/
│   └── working_principle.md
│
├── README.md
├── Makefile
└── LICENSE
```

## Compilation

```bash
make
```

## Execution

```bash
./vlsi_analyzer
```

Run with a custom input file:

```bash
./vlsi_analyzer data/sample_input.txt
```

## Testing

```bash
make test
```


## Sample Input

```text
INPUT A 1 0
INPUT B 1 0
INPUT C 0 0

GATE G1 AND 2.0 A B
GATE G2 OR 1.5 B C
GATE G3 XOR 2.5 G1 G2
GATE G4 NOT 1.0 G3

OUTPUT G4 8.0
```

## Sample Output

```text
===== VLSI TIMING ANALYSIS =====

Signal      Logic       Arrival    Required    Slack
------------------------------------------------------
A           1           0.00       2.50        2.50
B           1           0.00       2.50        2.50
C           0           0.00       4.00        4.00
G1          1           2.00       4.50        2.50
G2          1           1.50       4.50        3.00
G3          0           4.50       7.00        2.50
G4          1           5.50       8.00        2.50

Critical endpoint: G4
Worst timing slack: 2.50 ns
Timing Status: PASS
```

## Scope
- The project focuses on evaluating digital logic circuits and analyzing gate-level signal propagation, arrival times, and timing delays using C++.
- It identifies critical timing paths and calculates required times and timing slack to assess the basic timing performance of combinational VLSI circuits.

## Applications

1. VLSI circuit timing analysis.
2. Digital logic verification.
3. Gate delay evaluation.
4. Critical path identification.
5. Educational static timing analysis.

## Limitations

- Supports only basic combinational logic gates.
- Does not model sequential circuits or clock timing.
- Uses fixed gate delays instead of technology-based delay models.
- Does not include transistor-level simulation.
- Does not support industrial standard-cell libraries.


## Author
Sainath Reddy

## Language
C++ Programming language

## Domain
Electronics and Communication Engineering(ECE)

## License
Released under the MIT License.see LICENSE

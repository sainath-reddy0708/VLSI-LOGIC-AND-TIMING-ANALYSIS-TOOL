
# Working Principle

The VLSI Logic and Timing Analysis Tool analyzes
digital logic circuits using gate-level simulation
and static timing analysis concepts.

## 1. Circuit Input

The user provides primary inputs, logic gates,
gate delays, and output timing requirements.

## 2. Logic Gate Evaluation

The application evaluates AND, OR, NOT, NAND,
NOR, XOR, and XNOR logic operations.

## 3. Signal Propagation

Each gate receives signals from its connected
input nodes and generates an output signal.

## 4. Arrival Time Calculation

The arrival time of each gate output is calculated
using the maximum input arrival time and gate delay.

Formula:

Arrival Time = Maximum Input Arrival Time + Gate Delay

## 5. Required Time Calculation

Required times are propagated backward from the
output nodes through the connected logic gates.

Formula:

Required Input Time = Required Output Time - Gate Delay

## 6. Timing Slack Calculation

The tool calculates timing slack for each signal.

Formula:

Slack = Required Time - Arrival Time

Positive slack indicates that the timing requirement
is satisfied, while negative slack indicates a timing
violation.

## 7. Critical Path Analysis

The application tracks the predecessor signal that
determines the maximum arrival time at each gate.

This helps identify the critical timing path.

## 8. Final Result

The tool displays logic values, arrival times,
required times, timing slack, and timing status.

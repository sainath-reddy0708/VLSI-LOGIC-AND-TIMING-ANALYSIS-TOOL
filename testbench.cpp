
#include "project.h"
#include <cassert>
#include <sstream>
#include <iostream>

int main() {

    // Test AND gate
    assert(evaluateGate("AND", {1, 1}) == 1);
    assert(evaluateGate("AND", {1, 0}) == 0);

    // Test OR gate
    assert(evaluateGate("OR", {0, 1}) == 1);

    // Test NOT gate
    assert(evaluateGate("NOT", {0}) == 1);

    // Test NAND gate
    assert(evaluateGate("NAND", {1, 1}) == 0);

    // Test XOR gate
    assert(evaluateGate("XOR", {1, 0}) == 1);

    // Test XNOR gate
    assert(evaluateGate("XNOR", {1, 1}) == 1);

    // Test circuit parsing
    string input =
        "INPUT A 1 0\n"
        "INPUT B 0 0\n"
        "GATE G1 AND 2 A B\n"
        "OUTPUT G1 5\n";

    istringstream stream(input);

    Circuit circuit;
    string error;

    assert(parseCircuit(stream, circuit, error));

    vector<Signal> results;

    assert(analyzeCircuit(circuit, results, error));

    assert(results.size() == 3);
    assert(results[2].value == 0);
    assert(results[2].arrival == 2.0);

    cout << "All test cases passed successfully!\n";

    return 0;
}


#include "project.h"
#include <sstream>
#include <algorithm>
#include <iomanip>

bool parseCircuit(istream& in, Circuit& circuit,
                  string& error) {

    string line;
    int lineNumber = 0;

    while (getline(in, line)) {
        lineNumber++;

        if (line.empty() || line[0] == '#')
            continue;

        stringstream ss(line);
        string command;

        ss >> command;

        if (command == "INPUT") {
            Signal s;
            ss >> s.name >> s.value >> s.arrival;

            if (ss.fail() || (s.value != 0 && s.value != 1)) {
                error = "Invalid INPUT at line " +
                        to_string(lineNumber);
                return false;
            }

            s.required = numeric_limits<double>::infinity();
            s.predecessor = "";

            circuit.signals.push_back(s);
        }

        else if (command == "GATE") {
            Gate g;

            ss >> g.name >> g.type >> g.delay;

            if (ss.fail() || g.delay < 0) {
                error = "Invalid GATE at line " +
                        to_string(lineNumber);
                return false;
            }

            string input;

            while (ss >> input)
                g.inputs.push_back(input);

            circuit.gates.push_back(g);
        }

        else if (command == "OUTPUT") {
            string name;
            double required;

            ss >> name >> required;

            if (ss.fail()) {
                error = "Invalid OUTPUT at line " +
                        to_string(lineNumber);
                return false;
            }

            circuit.outputs.push_back({name, required});
        }

        else {
            error = "Unknown command at line " +
                    to_string(lineNumber);
            return false;
        }
    }

    if (circuit.signals.empty() || circuit.outputs.empty()) {
        error = "Circuit requires inputs and outputs.";
        return false;
    }

    return true;
}

int evaluateGate(const string& type,
                 const vector<int>& inputs) {

    if (type == "NOT" && inputs.size() == 1)
        return !inputs[0];

    if (type == "AND" && inputs.size() == 2)
        return inputs[0] && inputs[1];

    if (type == "OR" && inputs.size() == 2)
        return inputs[0] || inputs[1];

    if (type == "NAND" && inputs.size() == 2)
        return !(inputs[0] && inputs[1]);

    if (type == "NOR" && inputs.size() == 2)
        return !(inputs[0] || inputs[1]);

    if (type == "XOR" && inputs.size() == 2)
        return inputs[0] ^ inputs[1];

    if (type == "XNOR" && inputs.size() == 2)
        return !(inputs[0] ^ inputs[1]);

    throw invalid_argument("Invalid gate type or input count");
}

void displayResults(const vector<Signal>& signals) {

    cout << "\n===== VLSI TIMING ANALYSIS =====\n";

    cout << left << setw(12) << "Signal"
         << setw(12) << "Logic"
         << setw(15) << "Arrival"
         << setw(15) << "Required"
         << setw(12) << "Slack" << "\n";

    cout << string(66, '-') << "\n";

    for (const auto& s : signals) {

        cout << left << setw(12) << s.name
             << setw(12) << s.value
             << setw(15) << fixed << setprecision(2)
             << s.arrival;

        if (s.required == numeric_limits<double>::infinity()) {
            cout << setw(15) << "N/A"
                 << setw(12) << "N/A";
        }
        else {
            cout << setw(15) << s.required
                 << setw(12)
                 << s.required - s.arrival;
        }

        cout << "\n";
    }
}

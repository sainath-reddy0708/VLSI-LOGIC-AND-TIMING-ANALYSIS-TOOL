
#include "project.h"
#include <algorithm>
#include <stdexcept>

bool analyzeCircuit(const Circuit& circuit,
                    vector<Signal>& result,
                    string& error) {

    result = circuit.signals;

    unordered_map<string, int> index;

    for (int i = 0; i < (int)result.size(); i++) {
        if (!index.emplace(result[i].name, i).second) {
            error = "Duplicate signal: " + result[i].name;
            return false;
        }
    }

    vector<bool> completed(circuit.gates.size(), false);

    int remaining = circuit.gates.size();

    // Forward timing and logic propagation

    while (remaining > 0) {

        bool progress = false;

        for (int i = 0; i < (int)circuit.gates.size(); i++) {

            if (completed[i])
                continue;

            const Gate& g = circuit.gates[i];

            vector<int> values;
            double maxArrival = 0.0;
            string criticalInput;

            bool ready = true;

            for (const string& input : g.inputs) {

                if (index.find(input) == index.end()) {
                    ready = false;
                    break;
                }

                const Signal& s = result[index[input]];

                values.push_back(s.value);

                if (s.arrival > maxArrival) {
                    maxArrival = s.arrival;
                    criticalInput = input;
                }
            }

            if (!ready)
                continue;

            try {
                int outputValue =
                    evaluateGate(g.type, values);

                Signal output;

                output.name = g.name;
                output.value = outputValue;
                output.arrival = maxArrival + g.delay;
                output.required =
                    numeric_limits<double>::infinity();
                output.predecessor = criticalInput;

                if (index.find(g.name) != index.end()) {
                    error = "Duplicate signal: " + g.name;
                    return false;
                }

                index[g.name] = result.size();
                result.push_back(output);

            }
            catch (const exception& e) {
                error = e.what();
                return false;
            }

            completed[i] = true;
            remaining--;
            progress = true;
        }

        if (!progress) {
            error = "Unresolved dependency or cyclic circuit.";
            return false;
        }
    }

    // Set required times at output signals

    for (const auto& output : circuit.outputs) {

        if (index.find(output.first) == index.end()) {
            error = "Unknown output: " + output.first;
            return false;
        }

        int i = index[output.first];

        result[i].required =
            min(result[i].required, output.second);
    }

    // Backward required-time propagation

    for (int i = (int)circuit.gates.size() - 1;
         i >= 0; i--) {

        const Gate& g = circuit.gates[i];

        int outputIndex = index[g.name];

        double required = result[outputIndex].required;

        if (required == numeric_limits<double>::infinity())
            continue;

        for (const string& input : g.inputs) {

            int inputIndex = index[input];

            result[inputIndex].required =
                min(result[inputIndex].required,
                    required - g.delay);
        }
    }

    return true;
}


#include "project.h"
#include <fstream>

int main(int argc, char* argv[]) {

    string filename = "data/sample_input.txt";

    if (argc > 1)
        filename = argv[1];

    ifstream file(filename);

    if (!file) {
        cerr << "Error: Cannot open input file.\n";
        return 1;
    }

    Circuit circuit;
    string error;

    if (!parseCircuit(file, circuit, error)) {
        cerr << "Input Error: " << error << "\n";
        return 1;
    }

    vector<Signal> results;

    if (!analyzeCircuit(circuit, results, error)) {
        cerr << "Analysis Error: " << error << "\n";
        return 1;
    }

    displayResults(results);

    double worstSlack =
        numeric_limits<double>::infinity();

    string criticalSignal;

    for (const auto& s : results) {

        if (s.required != numeric_limits<double>::infinity()) {

            double slack = s.required - s.arrival;

            if (slack < worstSlack) {
                worstSlack = slack;
                criticalSignal = s.name;
            }
        }
    }

    cout << "\n===== ANALYSIS SUMMARY =====\n";

    cout << "Critical endpoint: "
         << criticalSignal << "\n";

    cout << "Worst timing slack: "
         << worstSlack << " ns\n";

    if (worstSlack >= 0)
        cout << "Timing Status: PASS\n";
    else
        cout << "Timing Status: FAIL\n";

    return 0;
}

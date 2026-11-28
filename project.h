
#ifndef PROJECT_H
#define PROJECT_H

#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <limits>

using namespace std;

struct Signal {
    string name;
    int value;
    double arrival;
    double required;
    string predecessor;
};

struct Gate {
    string name;
    string type;
    double delay;
    vector<string> inputs;
};

struct Circuit {
    vector<Signal> signals;
    vector<Gate> gates;
    vector<pair<string, double>> outputs;
};

bool parseCircuit(istream& in, Circuit& circuit,
                  string& error);

bool analyzeCircuit(const Circuit& circuit,
                    vector<Signal>& result,
                    string& error);

int evaluateGate(const string& type,
                 const vector<int>& inputs);

void displayResults(const vector<Signal>& signals);

#endif

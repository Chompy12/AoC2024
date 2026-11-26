#include "part2.h"

using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Usage: " << argv[0] << " <input-file>" << endl;
        return EXIT_FAILURE;
    }

    ifstream input(argv[1]);
    if (!input) {
        cerr << "Could not open " << argv[1] << endl;
        return EXIT_FAILURE;
    }

    string line;
    regex equation(R"((\d+): ((\d+ )+\d+))");
    regex number(R"(\d+)");
    long long calibrationResult = 0;
    long long neededValue;
    vector<long long> possibleValues;
    while (getline(input, line)) {
        string equationValues;
        smatch match;
        possibleValues.clear();
        if (regex_match(line, match, equation)) {
            neededValue = stoll(match[1].str());
            equationValues = match[2].str();
        } else {
            cerr << "File should be all equations" << endl;
            return EXIT_FAILURE;
        }
        for (sregex_iterator it(equationValues.begin(), equationValues.end(), number), end; it != end; ++it) {
            long long value = stol(it->str());
            if (possibleValues.size() == 0) {
                possibleValues.push_back(value);
            } else {
                for (int i = possibleValues.size() - 1; i >= 0; i--) {
                    long long value2 = possibleValues[i];
                    possibleValues.erase(possibleValues.begin() + i);
                    possibleValues.push_back(value + value2); // addition
                    possibleValues.push_back(value * value2); // multiplication
                    possibleValues.push_back(stoll(to_string(value2) + to_string(value)));
                }
            }
        }
        if (std::find(possibleValues.begin(), possibleValues.end(), neededValue) != possibleValues.end()) {
            calibrationResult += neededValue;
        }
    }
    cout << calibrationResult << endl;

    return EXIT_SUCCESS;
}
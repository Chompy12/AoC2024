#include "part1.h"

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

    map<char, vector<pair<int, int>>> antennaPositions;

    char tile;
    int x = 0;
    int y = 0;
    int width;
    while (input.get(tile)) {
        switch (tile) {
            case '\n':
                y++;
                width = x;
                x = 0;
                break;
            default:
                if (antennaPositions.find(tile) == antennaPositions.end()) {
                    antennaPositions[tile] = {};
                }
                antennaPositions[tile].push_back({x, y});
            case '.':
                x++;
                break;
        }
    }

    set<pair<int, int>> antinodePositions;
    for (const auto& [key, positions] : antennaPositions) {
        for (int i = 0; i < positions.size()-1; i++) {
            pair<int, int> pos1 = positions[i]; 
            for (int j = i + 1; j < positions.size(); j++) {
                pair<int, int> pos2 = positions[j];
                int xOff = pos2.first - pos1.first;
                int yOff = pos2.second - pos1.second;
                if ((pos1.first - xOff >= 0 && pos1.first - xOff < x) && (pos1.second - yOff >= 0 && pos1.second - yOff <= y)) 
                    antinodePositions.insert({pos1.first - xOff, pos1.second - yOff});
                if ((pos2.first + xOff >= 0 && pos2.first + xOff < x) && (pos2.second + yOff >= 0 && pos2.second + yOff <= y))
                    antinodePositions.insert({pos2.first + xOff, pos2.second + yOff});
            }
        }
    }

    cout << antinodePositions.size() << endl;

    return EXIT_SUCCESS;
}
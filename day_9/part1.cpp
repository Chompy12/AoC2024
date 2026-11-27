#include "part1.h"

using namespace std;

struct File {
    bool isEmpty = true;
    int ID = 0;
};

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

    vector<File> diskMap;

    char blockSizeChar;
    int blockSize;
    int blockID = 0;
    bool isFile = true;
    while (input.get(blockSizeChar)) {
        blockSize = blockSizeChar - '0';
        if (isFile == 1) {
            for (int i = 0; i < blockSize; i++) 
                diskMap.push_back({false, blockID});
        } else {
            blockID++;
            for (int i = 0; i < blockSize; i++) {
                diskMap.push_back({true, 0});
            }
        }
        isFile = !isFile;
    }

    bool swapMade;
    for (int i = diskMap.size()-1; i >= 0; i--) {
        swapMade = false;
        if (diskMap[i].isEmpty) continue;
        for (int j = 0; j < i; j++) {
            if (diskMap[j].isEmpty) {
                swap(diskMap[i], diskMap[j]);
                swapMade = true;
                break;
            }
        }
        if (!swapMade) break;
    }

    long long checksum = 0;
    for (int i = 0; i < diskMap.size(); i++) {
        if (diskMap[i].isEmpty) break;
        checksum += i * diskMap[i].ID;
    }

    cout << checksum << endl;

    return EXIT_SUCCESS;
}
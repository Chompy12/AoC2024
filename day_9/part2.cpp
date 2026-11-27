#include "part1.h"

using namespace std;

struct File {
    int size = 1;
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
        if (isFile == 1 && blockSize > 0) {
            diskMap.push_back({blockSize, false, blockID});
        } else {
            blockID++;
            diskMap.push_back({blockSize});
        }
        isFile = !isFile;
    }

    // move files around
    blockID++;
    for (int i = diskMap.size()-1; i >= 0; i--) {
        if (diskMap[i].isEmpty || diskMap[i].ID >= blockID) {
            continue;
        }
        blockID = diskMap[i].ID;
        int size = diskMap[i].size;
        for (int j = 0; j < i; j++) {
            if (diskMap[j].isEmpty && diskMap[j].size >= size) {
                int size2 = diskMap[j].size;
                diskMap.erase(diskMap.begin() + j);
                diskMap.insert(diskMap.begin() + j, {size, false, blockID});
                diskMap.insert(diskMap.begin() + j + 1, {size2-size});
                diskMap.erase(diskMap.begin() + i + 1);
                diskMap.insert(diskMap.begin() + i + 1, {size});
                break;
            }
        }
    }

    long long checksum = 0;
    int fileBlock = 0;
    for (int i = 0; i < diskMap.size(); i++) {
        if (diskMap[i].isEmpty) {
            fileBlock += diskMap[i].size;
            continue;
        }
        for (int j = 0; j < diskMap[i].size; j++) {
            checksum += fileBlock * diskMap[i].ID;
            fileBlock++;
        }
    }

    cout << checksum << endl;

    return EXIT_SUCCESS;
}
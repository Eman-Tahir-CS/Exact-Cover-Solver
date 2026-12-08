#include "PuzzleManager.h"

// Doubles the capacity of the records array when full
void PuzzleManager::resize(int newCapacity) {
    PuzzleRecord** newArr = new PuzzleRecord*[newCapacity];
    for (int i = 0; i < count; i++) {
        newArr[i] = records[i];
    }
    delete[] records;
    records = newArr;
    capacity = newCapacity;
}

// Constructor: allocates the dynamic array of PuzzleRecord pointers
PuzzleManager::PuzzleManager(int startCapacity) {
    if (startCapacity <= 0) {
        startCapacity = 64;
    }
    capacity = startCapacity;
    count = 0;
    records = new PuzzleRecord*[capacity];
}

// Deletes all owned PuzzleRecord objects and empties the hash table
void PuzzleManager::clear() {
    table.clear();
    for (int i = 0; i < count; i++) {
        delete records[i];
    }
    count = 0;
}

// Destructor: deletes all records and the pointer array
PuzzleManager::~PuzzleManager() {
    clear();
    delete[] records;
    records = nullptr;
}

// Adds a new puzzle record and indexes it in the hash table
bool PuzzleManager::addPuzzle(const string& id, const string& type, const string& diffOrN, const string& data) {
    if (id == "" || type == "" || table.find(id) != nullptr) {
        return false;
    }

    if (count == capacity) {
        resize(capacity * 2);
    }

    PuzzleRecord* rec = new PuzzleRecord;
    rec->id = id;
    rec->type = type;
    rec->difficultyOrN = diffOrN;
    rec->puzzleData = data;

    records[count] = rec;
    count++;

    table.insert(id, rec);
    return true;
}

// Looks up a puzzle by ID in O(1) average time
PuzzleRecord* PuzzleManager::getPuzzle(const string& id) const {
    return table.find(id);
}

bool PuzzleManager::hasPuzzle(const string& id) const {
    return (table.find(id) != nullptr);
}

int PuzzleManager::getCount() const {
    return count;
}

PuzzleRecord* PuzzleManager::getRecordByIndex(int index) const {
    if (index >= 0 && index < count) {
        return records[index];
    }
    return nullptr;
}

// Loads puzzles from a file formatted as: ID|TYPE|DIFFICULTY_OR_N|DATA
bool PuzzleManager::loadFromFile(const string& filePath) {
    ifstream inFile(filePath.c_str());
    if (!inFile.is_open()) {
        return false;
    }

    string line = "";
    while (getline(inFile, line)) {
        // Remove trailing '\r' on Windows
        if (line.length() > 0 && line[line.length() - 1] == '\r') {
            line = line.substr(0, line.length() - 1);
        }
        if (line == "") {
            continue;
        }

        // Find the 3 '|' characters
        int p1 = -1, p2 = -1, p3 = -1;
        for (int i = 0; i < (int)line.length(); i++) {
            if (line[i] == '|') {
                if (p1 == -1) p1 = i;
                else if (p2 == -1) p2 = i;
                else if (p3 == -1) p3 = i;
            }
        }

        if (p1 != -1 && p2 != -1 && p3 != -1) {
            string id = line.substr(0, p1);
            string type = line.substr(p1 + 1, p2 - p1 - 1);
            string diff = line.substr(p2 + 1, p3 - p2 - 1);
            string data = line.substr(p3 + 1);
            addPuzzle(id, type, diff, data);
        }
    }

    inFile.close();
    return true;
}

// Saves all puzzles to a file formatted as: ID|TYPE|DIFFICULTY_OR_N|DATA
bool PuzzleManager::saveToFile(const string& filePath) const {
    ofstream outFile(filePath.c_str());
    if (!outFile.is_open()) {
        return false;
    }

    for (int i = 0; i < count; i++) {
        outFile << records[i]->id << "|"
                << records[i]->type << "|"
                << records[i]->difficultyOrN << "|"
                << records[i]->puzzleData << "\n";
    }

    outFile.close();
    return true;
}

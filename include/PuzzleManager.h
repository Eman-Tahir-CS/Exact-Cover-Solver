#ifndef PUZZLE_MANAGER_H
#define PUZZLE_MANAGER_H

#include <iostream>
#include <fstream>
#include <string>
#include "PuzzleRecord.h"
#include "HashTable.h"


using namespace std;

// Manages all PuzzleRecord objects, owns their memory, and handles file save/load
class PuzzleManager {
private:
    PuzzleRecord** records; 
    int count;
    int capacity;
    HashTable table;

    void resize(int newCapacity);

    // Disable copying
    PuzzleManager(const PuzzleManager& other);
    PuzzleManager& operator=(const PuzzleManager& other);

public:
    PuzzleManager(int startCapacity = 64);
    ~PuzzleManager();

    bool addPuzzle(const string& id, const string& type, const string& diffOrN, const string& data);
    PuzzleRecord* getPuzzle(const string& id) const;
    bool hasPuzzle(const string& id) const;

    int getCount() const;
    PuzzleRecord* getRecordByIndex(int index) const;

    bool loadFromFile(const string& filePath);
    bool saveToFile(const string& filePath) const;
    void clear();
};

#endif

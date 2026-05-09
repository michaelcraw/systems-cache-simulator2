#ifndef SET_H
#define SET_H

#include "Block.h"
#include "AddressDecoder.h"
#include "Memory.h"
#include "PerformanceCounter.h"

class Set {
private:
    Block** blocks;
    int blockSize;
    int numBlocks;
    Memory* memory;
    AddressDecoder* decoder;
    PerformanceCounter* counter;

public:
    Set(int numBlocks, int blockSize, Memory* memory, AddressDecoder* decoder, PerformanceCounter* counter);
    ~Set();

    unsigned char read(unsigned long address);
    void write(unsigned long address, unsigned char value);

    void display(int setIndex) const;

private:
    Block* findBlock(unsigned long tag) const;
    Block* findEmptyBlock() const;
    Block* findLRUBlock() const;
};

#endif

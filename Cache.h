#ifndef CACHE_H
#define CACHE_H

#include "Set.h"
#include "Memory.h"
#include "AddressDecoder.h"
#include "PerformanceCounter.h"

class Cache {
private:
    int cacheSize;
    int blockSize;
    int associativity;
    int numSets;

    Memory* memory;
    Set** sets;
    AddressDecoder* decoder;
    PerformanceCounter* counter;  

public:
    Cache(Memory* memory, int cacheSize, int blockSize, int associativity);
    ~Cache();

    unsigned char read(unsigned long address);
    void write(unsigned long address, unsigned char value);
    void display() const;
};

#endif

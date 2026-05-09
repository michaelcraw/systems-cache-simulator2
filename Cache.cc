#include "Cache.h"
#include "PerformanceCounter.h"

#include <iostream>

Cache::Cache(Memory* memory, int cacheSize, int blockSize, int associativity) {
    this->memory = memory;
    this->cacheSize = cacheSize;
    this->blockSize = blockSize;
    this->associativity = associativity;

    numSets = cacheSize / (blockSize * associativity);

    decoder = new AddressDecoder(blockSize, numSets);
    counter = new PerformanceCounter();  

    sets = new Set*[numSets];
    for (int i = 0; i < numSets; ++i) {
        sets[i] = new Set(associativity, blockSize, memory, decoder, counter);  // ✅ Pass it here
    }
}

Cache::~Cache() {
    for (int i = 0; i < numSets; ++i) {
        delete sets[i];
    }
    delete[] sets;
    delete decoder;
    delete counter;  
}

unsigned char Cache::read(unsigned long address) {
    unsigned long setIndex = decoder->getSetIndex(address);
    return sets[setIndex]->read(address);
}

void Cache::write(unsigned long address, unsigned char value) {
    unsigned long setIndex = decoder->getSetIndex(address);
    sets[setIndex]->write(address, value);
}

void Cache::display() const {
    std::cout << "\nCACHE:\n";
    for (int i = 0; i < numSets; ++i) {
        sets[i]->display(i);
        std::cout << std::endl;
    }
    counter->display(); 
}

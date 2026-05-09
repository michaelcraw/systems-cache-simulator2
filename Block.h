#ifndef BLOCK_H
#define BLOCK_H

#include <chrono>
#include "Memory.h"

class Block {
private:
    unsigned char* data;
    int blockSize;
    unsigned long tag;
    bool valid;
    bool dirty;
    long timestamp;

    Memory* memory;

public:
    Block(int blockSize, Memory* memory);
    ~Block();

    unsigned char read(int offset);
    void write(int offset, unsigned char value);

    void loadFromMemory(unsigned long baseAddress, unsigned long tag);
    void saveToMemory(unsigned long baseAddress);

    void updateTimestamp();

    //getters
    bool isValid() const;
    bool isDirty() const;
    unsigned long getTag() const;
    long getTimestamp() const;

    void setValid(bool val);
    void setDirty(bool val);
    void setTag(unsigned long t);
};

#endif

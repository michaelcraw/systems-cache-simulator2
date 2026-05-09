#include "Block.h"

Block::Block(int blockSize, Memory* memory) {
    this->blockSize = blockSize;
    this->memory = memory;
    data = new unsigned char[blockSize];

    tag = 0;
    valid = false;
    dirty = false;
    timestamp = 0;
}

Block::~Block() {
    delete[] data;
}

unsigned char Block::read(int offset) {
    updateTimestamp();
    return data[offset];
}

void Block::write(int offset, unsigned char value) {
    updateTimestamp();
    data[offset] = value;
    dirty = true;
}

void Block::loadFromMemory(unsigned long baseAddress, unsigned long tag) {
    for (int i = 0; i < blockSize; ++i) {
        data[i] = memory->getByte(baseAddress + i);
    }
    this->tag = tag;
    valid = true;
    dirty = false;
    updateTimestamp();
}

void Block::saveToMemory(unsigned long baseAddress) {
    if (!dirty) return;
    for (int i = 0; i < blockSize; ++i) {
        memory->setByte(baseAddress + i, data[i]);
    }
    dirty = false;
}

void Block::updateTimestamp() {
    auto now = std::chrono::high_resolution_clock::now();
    timestamp = std::chrono::duration_cast<std::chrono::nanoseconds>(now.time_since_epoch()).count();
}

bool Block::isValid() const { return valid; }
bool Block::isDirty() const { return dirty; }
unsigned long Block::getTag() const { return tag; }
long Block::getTimestamp() const { return timestamp; }

void Block::setValid(bool val) { valid = val; }
void Block::setDirty(bool val) { dirty = val; }
void Block::setTag(unsigned long t) { tag = t; }

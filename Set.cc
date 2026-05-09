#include "Set.h"
#include <iostream>
#include <iomanip>

Set::Set(int numBlocks, int blockSize, Memory* memory, AddressDecoder* decoder, PerformanceCounter* counter) {
    this->numBlocks = numBlocks;
    this->blockSize = blockSize;
    this->memory = memory;
    this->decoder = decoder;
    this->counter = counter;

    blocks = new Block*[numBlocks];
    for (int i = 0; i < numBlocks; ++i) {
        blocks[i] = new Block(blockSize, memory);
    }
}

Set::~Set() {
    for (int i = 0; i < numBlocks; ++i) {
        delete blocks[i];
    }
    delete[] blocks;
}

unsigned char Set::read(unsigned long address) {
    unsigned long tag = decoder->getTag(address);
    unsigned long blockOffset = decoder->getBlockOffset(address);
    unsigned long blockAddress = decoder->getBlockAddress(address);

    Block* block = findBlock(tag);
    if (block != nullptr) {
        counter->recordHit();
        return block->read(blockOffset);
    }

    counter->recordMiss();

    block = findEmptyBlock();
    if (block == nullptr) {
        block = findLRUBlock();
        if (block->isDirty()) {
            block->saveToMemory(decoder->getBlockAddress(address));
            counter->recordWriteback();
        }
    }

    block->loadFromMemory(blockAddress, tag);
    return block->read(blockOffset);
}

void Set::write(unsigned long address, unsigned char value) {
    unsigned long tag = decoder->getTag(address);
    unsigned long blockOffset = decoder->getBlockOffset(address);
    unsigned long blockAddress = decoder->getBlockAddress(address);

    Block* block = findBlock(tag);
    if (block != nullptr) {
        counter->recordHit();
        block->write(blockOffset, value);
        return;
    }

    counter->recordMiss();

    block = findEmptyBlock();
    if (block == nullptr) {
        block = findLRUBlock();
        if (block->isDirty()) {
            block->saveToMemory(decoder->getBlockAddress(address));
            counter->recordWriteback();
        }
    }

    block->loadFromMemory(blockAddress, tag);
    block->write(blockOffset, value);
}

Block* Set::findBlock(unsigned long tag) const {
    for (int i = 0; i < numBlocks; ++i) {
        if (blocks[i]->isValid() && blocks[i]->getTag() == tag) {
            return blocks[i];
        }
    }
    return nullptr;
}

Block* Set::findEmptyBlock() const {
    for (int i = 0; i < numBlocks; ++i) {
        if (!blocks[i]->isValid()) {
            return blocks[i];
        }
    }
    return nullptr;
}

Block* Set::findLRUBlock() const {
    Block* lru = blocks[0];
    for (int i = 1; i < numBlocks; ++i) {
        if (blocks[i]->getTimestamp() < lru->getTimestamp()) {
            lru = blocks[i];
        }
    }
    return lru;
}

void Set::display(int setIndex) const {
    std::cout << "  Set " << setIndex << "\n";
    std::cout << "    Blocks\n";
    for (int i = 0; i < numBlocks; ++i) {
        std::cout << "    " << i << ":\n";
        std::cout << "      valid: " << blocks[i]->isValid()
                  << "    tag: " << blocks[i]->getTag()
                  << "    dirty: " << blocks[i]->isDirty()
                  << "    timestamp: " << blocks[i]->getTimestamp() << "\n      ";
        for (int j = 0; j < blockSize; ++j) {
            std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)blocks[i]->read(j) << "  ";
        }
        std::cout << std::dec << "\n";
    }
}

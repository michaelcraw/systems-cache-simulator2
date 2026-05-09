#include <iostream>
#include <iomanip>
#include "Memory.h"

Memory::Memory(int size) {
    this->size = size;
    data = new unsigned char[size];
    for (int i = 0; i < size; ++i) {
        data[i] = i % 255;
    }
}

Memory::~Memory() {
    delete[] data;
}

unsigned char Memory::getByte(unsigned long address) const {
    if (address >= (unsigned long)size) {
        throw std::out_of_range("Memory access out of bounds");
    }
    return data[address];
}

void Memory::setByte(unsigned long address, unsigned char value) {
    if (address >= (unsigned long)size) {
        throw std::out_of_range("Memory access out of bounds");
    }
    data[address] = value;
}

int Memory::getSize() const {
    return size;
}

void Memory::display() const {
    for (int i = 0; i < size; ++i) {
        std::cout << std::hex << std::setw(2) << std::setfill('0') << (int)data[i] << "  ";
        if ((i + 1) % 16 == 0) std::cout << std::endl;
    }
    std::cout << std::dec; // reset to decimal output
}

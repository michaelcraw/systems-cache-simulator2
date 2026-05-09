#include "AddressDecoder.h"
#include <cmath>

AddressDecoder::AddressDecoder(int blockSize, int numSets) {
    blockOffsetBits = log2(blockSize);
    setIndexBits = log2(numSets);
}

unsigned long AddressDecoder::getTag(unsigned long address) const {
     return address>> (blockOffsetBits + setIndexBits);
}

unsigned long AddressDecoder::getSetIndex(unsigned long address) const {
    return (address >> blockOffsetBits) &((1 << setIndexBits) - 1);
}

unsigned long AddressDecoder::getBlockOffset(unsigned long address) const {
    return address & ((1 << blockOffsetBits)- 1);
}

unsigned long AddressDecoder::getBlockAddress(unsigned long address) const {
    return address >> blockOffsetBits << blockOffsetBits;
}

int AddressDecoder::getBlockSize() const {
    return (1 << blockOffsetBits);
}

int AddressDecoder::getNumSets()const{
    return (1<< setIndexBits);
}

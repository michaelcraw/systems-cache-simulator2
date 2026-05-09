#ifndef ADDRESSDECODER_H
#define ADDRESSDECODER_H

class AddressDecoder {
private:
    int blockOffsetBits;
    int setIndexBits;

public:
    AddressDecoder(int blockSize, int numSets);

    unsigned long getTag(unsigned long address) const;
    unsigned long getSetIndex(unsigned long address) const;
    unsigned long getBlockOffset(unsigned long address) const;
    unsigned long getBlockAddress(unsigned long address) const;

    int getBlockSize() const;
    int getNumSets() const;
};

#endif

#include <iostream>
#include <iomanip>
#include "Memory.h"
#include "AddressDecoder.h"
#include "Block.h"
#include "Set.h"
#include "Cache.h"

void testMemory() {
    Memory mem(32);
    std::cout << "Initial Memory:\n";
    mem.display();
}

void testDecoder() {
    AddressDecoder decoder(4, 2);
    unsigned long address = 0x1B;
    std::cout << "\nTesting AddressDecoder:\n";
    std::cout << "Address: 0x" << std::hex << address << std::dec << "\n";
    std::cout << "Tag: " << decoder.getTag(address) << "\n";
    std::cout << "Set Index: " << decoder.getSetIndex(address) << "\n";
    std::cout << "Block Offset: " << decoder.getBlockOffset(address) << "\n";
    std::cout << "Block Address: 0x" << std::hex << decoder.getBlockAddress(address) << std::dec << "\n";
}

void testBlock() {
    std::cout << "\nTesting Block:\n";
    Memory mem(32);
    Block block(4, &mem);
    block.loadFromMemory(0x00, 0x00);
    block.write(2, 0xFF);
    std::cout << "Byte at offset 2 (should be 0xFF): " << std::hex << static_cast<int>(block.read(2)) << std::dec << "\n";
    block.saveToMemory(0x00);
    std::cout << "Memory after block write/save:\n";
    mem.display();
}

void testSet() {
    Memory mem(32);
    AddressDecoder decoder(4, 2);
    PerformanceCounter counter;
    Set set(2, 4, &mem, &decoder, &counter); // 2 blocks per set

    std::cout << "\nTesting Set:\n";
    std::cout << "Read from 0x00: " << std::hex << static_cast<int>(set.read(0x00)) << std::dec << "\n";
    set.write(0x04, 0xAB);
    std::cout << "Read from 0x04 after write: " << std::hex << static_cast<int>(set.read(0x04)) << std::dec << "\n";
    set.display(0);
    counter.display();
}

void testCache() {
    std::cout << "\nTesting Cache:\n";
    Memory mem(32);
    Cache cache(&mem, 16, 4, 2);

    cache.write(0x08, 0xAB);
    std::cout << "Read after write to 0x08: " << std::hex << static_cast<int>(cache.read(0x08)) << std::dec << "\n";

    cache.display();
    mem.display();
}

void testNwayDetail() {
    std::cout << "-------------------------------------------------------------------\n";
    std::cout << "-------------------------------------------------------------------\n";
    std::cout << "-------------------------------------------------------------------\n";
    std::cout << "Cache Simulator Nway Detailed Test\n";

    Memory* m = new Memory(32);
    Cache* c = new Cache(m, 16, 4, 2);

    m->display();
    c->display();

    std::cout << "-------------------------------------------------------------------\n";
    std::cout << "READ 0\n";
    std::cout << static_cast<int>(c->read(0)) << "\n";
    m->display();
    c->display();

    std::cout << "-------------------------------------------------------------------\n";
    std::cout << "READ 2\n";
    std::cout << static_cast<int>(c->read(2)) << "\n";
    m->display();
    c->display();

    std::cout << "-------------------------------------------------------------------\n";
    std::cout << "READ 4\n";
    std::cout << static_cast<int>(c->read(4)) << "\n";
    m->display();
    c->display();

    std::cout << "-------------------------------------------------------------------\n";
    std::cout << "READ 10\n";
    std::cout << static_cast<int>(c->read(10)) << "\n";
    m->display();
    c->display();
}

int main() {
    testMemory();
    testDecoder();
    testBlock();
    testSet();
    testCache();
    testNwayDetail();  

    return 0;
}

#ifndef PERFORMANCECOUNTER_H
#define PERFORMANCECOUNTER_H

#include <iostream>
#include <iomanip>

class PerformanceCounter {
private:
    int accesses;
    int hits;
    int misses;
    int writebacks;

public:
    PerformanceCounter();

    void recordHit();
    void recordMiss();
    void recordWriteback();

    void display() const;
};

#endif

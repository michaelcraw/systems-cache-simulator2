#include "PerformanceCounter.h"

PerformanceCounter::PerformanceCounter() {
    accesses = 0;
    hits = 0;
    misses = 0;
    writebacks = 0;
}

void PerformanceCounter::recordHit() {
    accesses++;
    hits++;
}

void PerformanceCounter::recordMiss() {
    accesses++;
    misses++;
}

void PerformanceCounter::recordWriteback() {
    writebacks++;
}

void PerformanceCounter::display() const {
    double missPerc = accesses > 0 ? (100.0 * misses / accesses) : 0.0;
    double writebackPerc = accesses > 0 ? (100.0 * writebacks / accesses) : 0.0;

    std::cout << "Accesses:     " << accesses << "\n";
    std::cout << "Hits:         " << hits << "\n";
    std::cout << "Misses:       " << misses << "\n";
    std::cout << "Writebacks:   " << writebacks << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Miss Perc:    " << missPerc << "\n";
    std::cout << "Writeback Perc: " << writebackPerc << "\n";
}

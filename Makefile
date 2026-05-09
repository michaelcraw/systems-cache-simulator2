all: main

main: Simulation.o Memory.o AddressDecoder.o Block.o Set.o Cache.o PerformanceCounter.o
	g++ -o main Simulation.o Memory.o AddressDecoder.o Block.o Set.o Cache.o PerformanceCounter.o

Simulation.o: Simulation.cc Memory.h AddressDecoder.h Block.h
	g++ -c Simulation.cc

Memory.o: Memory.cc Memory.h
	g++ -c Memory.cc

AddressDecoder.o: AddressDecoder.cc AddressDecoder.h
	g++ -c AddressDecoder.cc

Block.o: Block.cc Block.h Memory.h
	g++ -c Block.cc

Set.o: Set.cc Set.h Block.h Memory.h AddressDecoder.h
	g++ -c Set.cc

Cache.o: Cache.cc Cache.h Set.h Memory.h AddressDecoder.h
	g++ -c Cache.cc

PerformanceCounter.o: PerformanceCounter.cc PerformanceCounter.h
	g++ -c PerformanceCounter.cc


clean:
	rm -f *.o main

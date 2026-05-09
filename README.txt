Michael Crawford

I did the project by myself.


How to run:

in order for this to run you need to build the files with "make" command in the termninal
to clean up type "make clean' command. Then "./main" will run it after compiling.

you will see a step by step simulation  of cache operations 
-cache hits/misses
-LRU block replacement
-Final memory/cache states
-performance summary(hit/miss/writemabck counts and percentages)


----BREIF DESCRIPTION OF EACH FILE-----

main.cc: runs the simulation including meory and cache teste and displays output.

Memory.h/Memory.cc: simulates main memory using byte array with methods for reading, writing, and displaying contents.

Block.h/Block.cc: Represents a single cache block, stoering bytes, metadata, and provoding read/write/save funtionality.

Set.h/Set.cc: manages a group of blocks, handles LRU replacement, and reads/writes via ddress decoding.

cache.h/cache.cc: controls all sets, routes memory access to the corrects set and tracks performance statistics.
AddressDecoder.h/AddressDecoder.cc: extracts tage, setindex, block offset, and block address from a given memory address.

PerformanceCounter.h/PerformanceCounter.cc: tracks and displays performace metrics like hit/miss counts and writeback percentages.

OUTPUT:

Initial Memory:
00  01  02  03  04  05  06  07  08  09  0a  0b  0c  0d  0e  0f  
10  11  12  13  14  15  16  17  18  19  1a  1b  1c  1d  1e  1f  

Testing AddressDecoder:
Address: 0x1b
Tag: 3
Set Index: 0
Block Offset: 3
Block Address: 0x18

Testing Block:
Byte at offset 2 (should be 0xFF): ff
Memory after block write/save:
00  01  ff  03  04  05  06  07  08  09  0a  0b  0c  0d  0e  0f  
10  11  12  13  14  15  16  17  18  19  1a  1b  1c  1d  1e  1f  

Testing Set:
Read from 0x00: 0
Read from 0x04 after write: ab
  Set 0
    Blocks
    0:
      valid: 1    tag: 0    dirty: 1    timestamp: 1749082826397835599
      ab  01  02  03  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 0
      00  00  00  00  
Accesses:     3
Hits:         2
Misses:       1
Writebacks:   0
Miss Perc:    33.33
Writeback Perc: 0.00

Testing Cache:
Read after write to 0x08: ab

CACHE:
  Set 0
    Blocks
    0:
      valid: 1    tag: 1    dirty: 1    timestamp: 1749082826397915625
      ab  09  0a  0b  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 0
      00  00  00  00  

  Set 1
    Blocks
    0:
      valid: 0    tag: 0    dirty: 0    timestamp: 0
      00  00  00  00  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 0
      00  00  00  00  

Accesses:     2
Hits:         1
Misses:       1
Writebacks:   0
Miss Perc:    50.00
Writeback Perc: 0.00
00  01  02  03  04  05  06  07  08  09  0a  0b  0c  0d  0e  0f  
10  11  12  13  14  15  16  17  18  19  1a  1b  1c  1d  1e  1f  
-------------------------------------------------------------------
-------------------------------------------------------------------
-------------------------------------------------------------------
Cache Simulator Nway Detailed Test
00  01  02  03  04  05  06  07  08  09  0a  0b  0c  0d  0e  0f  
10  11  12  13  14  15  16  17  18  19  1a  1b  1c  1d  1e  1f  

CACHE:
  Set 0
    Blocks
    0:
      valid: 0    tag: 0    dirty: 0    timestamp: 0
      2b  95  a3  db  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 0
      0b  2d  73  e9  

  Set 1
    Blocks
    0:
      valid: 0    tag: 0    dirty: 0    timestamp: 0
      0b  2d  73  e9  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 0
      00  00  00  00  

Accesses:     0
Hits:         0
Misses:       0
Writebacks:   0
Miss Perc:    0.00
Writeback Perc: 0.00
-------------------------------------------------------------------
READ 0
0
00  01  02  03  04  05  06  07  08  09  0a  0b  0c  0d  0e  0f  
10  11  12  13  14  15  16  17  18  19  1a  1b  1c  1d  1e  1f  

CACHE:
  Set 0
    Blocks
    0:
      valid: 1    tag: 0    dirty: 0    timestamp: 1749082826398131908
      00  01  02  03  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 1749082826398071471
      0b  2d  73  e9  

  Set 1
    Blocks
    0:
      valid: 0    tag: 0    dirty: 0    timestamp: 1749082826398090478
      0b  2d  73  e9  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 1749082826398100781
      00  00  00  00  

Accesses:     1
Hits:         0
Misses:       1
Writebacks:   0
Miss Perc:    100.00
Writeback Perc: 0.00
-------------------------------------------------------------------
READ 2
2
00  01  02  03  04  05  06  07  08  09  0a  0b  0c  0d  0e  0f  
10  11  12  13  14  15  16  17  18  19  1a  1b  1c  1d  1e  1f  

CACHE:
  Set 0
    Blocks
    0:
      valid: 1    tag: 0    dirty: 0    timestamp: 1749082826398233171
      00  01  02  03  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 1749082826398172499
      0b  2d  73  e9  

  Set 1
    Blocks
    0:
      valid: 0    tag: 0    dirty: 0    timestamp: 1749082826398192088
      0b  2d  73  e9  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 1749082826398202622
      00  00  00  00  

Accesses:     2
Hits:         1
Misses:       1
Writebacks:   0
Miss Perc:    50.00
Writeback Perc: 0.00
-------------------------------------------------------------------
READ 4
4
00  01  02  03  04  05  06  07  08  09  0a  0b  0c  0d  0e  0f  
10  11  12  13  14  15  16  17  18  19  1a  1b  1c  1d  1e  1f  

CACHE:
  Set 0
    Blocks
    0:
      valid: 1    tag: 0    dirty: 0    timestamp: 1749082826398263513
      00  01  02  03  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 1749082826398273988
      0b  2d  73  e9  

  Set 1
    Blocks
    0:
      valid: 1    tag: 0    dirty: 0    timestamp: 1749082826398338676
      04  05  06  07  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 1749082826398306114
      00  00  00  00  

Accesses:     3
Hits:         1
Misses:       2
Writebacks:   0
Miss Perc:    66.67
Writeback Perc: 0.00
-------------------------------------------------------------------
READ 10
10
00  01  02  03  04  05  06  07  08  09  0a  0b  0c  0d  0e  0f  
10  11  12  13  14  15  16  17  18  19  1a  1b  1c  1d  1e  1f  

CACHE:
  Set 0
    Blocks
    0:
      valid: 1    tag: 0    dirty: 0    timestamp: 1749082826398374215
      00  01  02  03  
    1:
      valid: 1    tag: 1    dirty: 0    timestamp: 1749082826398449386
      08  09  0a  0b  

  Set 1
    Blocks
    0:
      valid: 1    tag: 0    dirty: 0    timestamp: 1749082826398405934
      04  05  06  07  
    1:
      valid: 0    tag: 0    dirty: 0    timestamp: 1749082826398416493
      00  00  00  00  

Accesses:     4
Hits:         1
Misses:       3
Writebacks:   0
Miss Perc:    75.00
Writeback Perc: 0.00



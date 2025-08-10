#ifndef CONFIG_H
#define CONFIG_H
#define physicalMemorySize ( 1ULL << 32 ) //physical Memory Size
#define logicalMemorySize ( 1ULL << 32 ) //Logical Memory Size
#define PAGE_SIZE 4096 //Page Size
#define PTESize 4 //Page Table Entry Size
#define MAX_MEMORY_REQ 15


#define TRACE_FILE_PATH "traces/tracefile_4KB_4GB_4GB.txt"
#define MAP_IMPLEMENTATION 1
#define SINGLE_LEVEL_IMPLEMENTATION 2
#define TWO_LEVEL_IMPLEMENTATION 3

#define TRACE_FILE_NAME "traces/trace.txt"


#define TEXT_SECTION_START_ADDRESS 0x00400000//text section starting address
#define DATA_SECTION_START_ADDRESS 0x01000000 //data section starting address
#define HEAP_SECTION_START_ADDRESS 0x02000000 //heap section starting address
#define SHARED_LIB_SECTION_START_ADDRESS 0x03000000 //shared library starting address
#define STACK_SECTION_START_ADDRESS 0x05000000 //stack section starting address(increases downward)
#include <vector>
#include<math.h>

const int pageOffsetBit = log2(PAGE_SIZE);
const int firstLevelEntrySizeInBits = (log2(logicalMemorySize) - log2(PAGE_SIZE))/2;
const int secondLevelEntrySizeInBits = log2(logicalMemorySize) - (pageOffsetBit + firstLevelEntrySizeInBits);

#endif
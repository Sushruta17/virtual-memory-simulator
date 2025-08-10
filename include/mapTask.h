#ifndef MAPTASK_H
#define MAPTASK_H

#include <map>

class mapTask {
private:
    std::map<long long int, long long int> pageTable;
    long long int hit = 0, miss = 0;
public:
//This function checks and allocates physical address to logical address if not allocated
    void memoryRequest(long long int logicalAddress, long long int size);
    long long int pageHit();//Returns the page hit values
    long long int pageMiss();//Returns the page miss values
    long long int physicalAddress(long long int logicalAddress);//Returns the physical address on the request of logical address
    long long int pageTableSize();//Calculate and returns the page Table size
    long long int physicalMemoryAllocationSize();//Returns the total physical memory allocated to the task
};

#endif // MAPTASK_H

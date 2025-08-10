#ifndef SINGLELEVELTASK_H
#define SINGLELEVELTASK_H

#include <vector>
#include"config.h"

class singleLevelTask {
private:
    std::vector<unsigned long long int> pageTable;
    long long int hit = 0, miss = 0;
public:
    singleLevelTask(unsigned long long int size = logicalMemorySize/PAGE_SIZE);//create a vector of total logical memory
    void memoryRequest(unsigned long long int logicalAddress, long long int size);//This function checks and allocates physical address to logical address if not allocated
    long long int pageHit();//Returns the page hit values
    long long int pageMiss();//Returns the page miss values
    long long int physicalAddress(unsigned long int logicalAddress);//Returns the physical address on the request of logical address
    long long int pageTableSize();//Calculate and returns the page Table size
    long long int physicalMemoryAllocationSize();//Returns the total physical memory allocated to the task
};

#endif // SINGLELEVELTASK_H

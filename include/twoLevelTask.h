#ifndef TWO_LEVEL_H
#define TWO_LEVEL_H

#define firstLevelPageSize pow(2,firstLevelEntrySizeInBits)
#define secondLevelPageSize pow(2,secondLevelEntrySizeInBits)
#include <iostream>
#include <vector>
#include"config.h"
#include <cmath>



using namespace std;

class twoLevel {//This class is mapped from from first level pagetable whwn there is an entry
private:
    std::vector<long long int> secondLevelPage;

public:
    twoLevel() {
        long long int arraySize = pow(2, secondLevelEntrySizeInBits);//initializes the second level on an incoming input
        secondLevelPage.resize(arraySize, -1);
    }

    void setPhysicalAddress(long long int index, long long int physicalAddress) {//set physical adddress in the vector of second table
        if (index < secondLevelPage.size()) {
            secondLevelPage[index] = physicalAddress; 
        }
    }

    long long int getPhysicalPageNumber(long long int index) const { //returns the physical address
        if (index < secondLevelPage.size()) {
            return secondLevelPage[index];
        }
        return -1; // Return -1 if index is out of bounds
    }
};

class twoLevelTask {
private:
    long long int hit = 0, miss = 0;
    std::vector<twoLevel*> firstLevel;

public:
    twoLevelTask() {
        firstLevel.resize(firstLevelPageSize, nullptr);//on an every new task it initializes the page table to nullpter
    }

    void mapToTable(long long int logicalIndex, long long int physicalAddress);//mappes the logical address value to a physical ddress
    long long int physicalAddress(long long int logicalAddress);//returns the physical address on incoming logical address
    long long int findPage(long long int logicalIndex);//find the frame address
    void memoryRequest(long long int logicalAddress, long long int size);//assign memory on incoming request
    long long int pageHit();//returns the pagehit value
    long long int pageMiss();//returns the pagemiss value
    long long int pageTableSize();//returns the pagetable size
    long long int physicalMemoryAllocationSize();//returns the physical memory allocation size
};

#endif // TWO_LEVEL_H

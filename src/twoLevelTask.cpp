#include "twoLevelTask.h"
#include "memoryManager.h"
#include "config.h"
#include <iostream>
using namespace std;
extern memoryManager mManager;

void twoLevelTask::mapToTable(long long int logicalIndex, long long int physicalAddress) {
    long long int topIndex = (logicalIndex >> secondLevelEntrySizeInBits); //divided to 2^(number of bits for second pagetable index) 
		long long int logicalAnd = pow(2,secondLevelEntrySizeInBits) - 1;
		long long int secondIndex = logicalIndex & logicalAnd;//To get the value of only second level page size index
		if(firstLevel[topIndex] == nullptr)
		{
			firstLevel[topIndex] = new twoLevel(); //initialize the values to -1 if the page table in first index is empty
		}

		firstLevel[topIndex]->setPhysicalAddress(secondIndex,physicalAddress);
}

long long int twoLevelTask::physicalAddress(long long int logicalAddress) {//returns physical address 
        long long int physicalPageNumber;
		int topAnd = secondLevelEntrySizeInBits + pageOffsetBit;
		long long int topIndex = (logicalAddress >> topAnd );
		int secondAnd = pow(2,secondLevelEntrySizeInBits)-1;
		long long int secondIndex = (logicalAddress >> pageOffsetBit ) & secondAnd;
		long long int pageOffset = logicalAddress & (PAGE_SIZE-1);//Gives the page offset
 		if(firstLevel[topIndex] == nullptr)
		{
			return -1;
		}
		physicalPageNumber = firstLevel[topIndex]-> getPhysicalPageNumber(secondIndex);
		if(physicalPageNumber == -1)
		{
			return -1;
			
		}
		physicalPageNumber = physicalPageNumber + pageOffset;
		return physicalPageNumber;
}

long long int twoLevelTask::findPage(long long int logicalIndex) {
   long long int physicalPageNumber;
		long long int topIndex = (logicalIndex >> secondLevelEntrySizeInBits); //& for getting only lower 10 bit values
		long long int logicalAnd = pow(2,secondLevelEntrySizeInBits) - 1;
		long long int secondIndex = logicalIndex & logicalAnd;
		if(firstLevel[topIndex] == nullptr)
		{
			return -1;
		}
		

		physicalPageNumber = firstLevel[topIndex]->getPhysicalPageNumber(secondIndex);
		if(physicalPageNumber == -1)
		{
			return -1;
			
		}
		return physicalPageNumber;
}

void twoLevelTask::memoryRequest(long long int logicalAddress, long long int size) {
    long long int totalPageNeeded,i,initialLogicalPage;
		totalPageNeeded = (size + PAGE_SIZE -1) / PAGE_SIZE;
		
		initialLogicalPage = logicalAddress / PAGE_SIZE;
		for(i=0;i<totalPageNeeded;i++)
		{
			initialLogicalPage +=i;
			
			if(findPage(initialLogicalPage) == -1)
			{
				long long int physicalMemoryAllocation = mManager.initializePhysicalAddress();
				if(physicalMemoryAllocation == -1)
				{
					cout<<"No physical Memory is not available for allocation for the task "<<endl;
					return;
				}
				
				mapToTable(initialLogicalPage,physicalMemoryAllocation);
				miss++; //calculate the page miss
				initialLogicalPage-=i;
				
			}
			else
			{

				hit++; //calculate the pagehit
				initialLogicalPage-=i;
				
			}
		}

}

long long int twoLevelTask::pageHit() {
    return hit;//returns total pagehit value
}

long long int twoLevelTask::pageMiss() {
    return miss;//returns total pagemiss value
}

long long int twoLevelTask::pageTableSize() {
  long long int index,j;
		long int count=0;
		for(index=0;index<firstLevelPageSize;index++){
			if(firstLevel[index]==nullptr)
			{
				continue;
			}
			count++;
		}
		
		if(count != 0)
		{
			return ((firstLevelPageSize * PTESize) + (count * PTESize * secondLevelPageSize));
		}else{
			return 0; //if count 0 means no first level or second level is allocated to the task
		}
}

long long int twoLevelTask::physicalMemoryAllocationSize() {
    long long int index,j;
		int count=0;
		for(index=0;index<firstLevelPageSize;index++){
			if(firstLevel[index] == nullptr)
				{
					continue;
				}
			for(j=0;j<secondLevelPageSize;j++)
			{
				
				if((firstLevel[index]->getPhysicalPageNumber(j)) != -1)
				{
				count++;
				}
			}
		}
		
		
		return count * PAGE_SIZE;

	}


#ifndef MEMORYMANAGER_H
#define MEMORYMANAGER_H
#include<vector>

class memoryManager{
private:
	std::vector<bool> totalPhysicalPage;//This vector store all the physical address to be allocated
public:
	memoryManager();
	long long int initializePhysicalAddress();//This function return physical free physical address on request by I/O manager
	void setFreePage(long long int address);//This function free the allocated physical page on the given logical address
	long long int totalFreePages();//This function calculates the free Frames in physical address
};

#endif

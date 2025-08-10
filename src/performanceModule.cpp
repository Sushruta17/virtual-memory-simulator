#include "performanceModule.h"
#include<vector>
performanceModule::performanceModule(memoryManager& mm) : memoryM(mm) {}

template <typename TaskType>
long long int performanceModule::getTotalMemoryForTaskPageTables(std::vector<TaskType> &tasks) {
    long long int totalPageTableSize = 0;
    for (auto &task : tasks) {
        totalPageTableSize += task.pageTableSize();
    }
    return totalPageTableSize;
}

// Generic total allocated physical memory
template <typename TaskType>
long long int performanceModule::getAllocatedPhysicalMemoryForTask(std::vector<TaskType> &tasks) {
    long long int totalPhysicalMemoryAllocated = 0;
    for (auto &task : tasks) {
        totalPhysicalMemoryAllocated += task.physicalMemoryAllocationSize();
    }
    return totalPhysicalMemoryAllocated;
}



////below function returns total free memeory 
long long int performanceModule::getAvailableFreeSpace() {
    return memoryM.totalFreePages() * PAGE_SIZE;
}

// These lines force code generation for these template types.
template long long int performanceModule::getTotalMemoryForTaskPageTables<mapTask>(std::vector<mapTask> &);
template long long int performanceModule::getTotalMemoryForTaskPageTables<singleLevelTask>(std::vector<singleLevelTask> &);
template long long int performanceModule::getTotalMemoryForTaskPageTables<twoLevelTask>(std::vector<twoLevelTask> &);

template long long int performanceModule::getAllocatedPhysicalMemoryForTask<mapTask>(std::vector<mapTask> &);
template long long int performanceModule::getAllocatedPhysicalMemoryForTask<singleLevelTask>(std::vector<singleLevelTask> &);
template long long int performanceModule::getAllocatedPhysicalMemoryForTask<twoLevelTask>(std::vector<twoLevelTask> &);

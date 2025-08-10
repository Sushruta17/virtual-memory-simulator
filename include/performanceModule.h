#ifndef PERFORMANCE_MODULE_H
#define PERFORMANCE_MODULE_H

#include <vector>
#include "memoryManager.h"
#include "mapTask.h"
#include "singleLevelTask.h"
#include "twoLevelTask.h"

class performanceModule {
private:
    memoryManager& memoryM;

public:
    inline performanceModule(memoryManager& mm);
    
    //total page table size
    template <typename TaskType>
    long long int getTotalMemoryForTaskPageTables(std::vector<TaskType> &tasks);

    //total physical memory size
    template <typename TaskType>
    long long int getAllocatedPhysicalMemoryForTask(std::vector<TaskType> &tasks);

    inline long long int getAvailableFreeSpace(); // Available physical memory size
};

#endif // PERFORMANCE_MODULE_H

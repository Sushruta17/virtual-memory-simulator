#ifndef INPUT_OUTPUT_MANAGER_H
#define INPUT_OUTPUT_MANAGER_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <type_traits>
#include "memoryManager.h"       // Include your memoryManager header
#include "mapTask.h"             // Include your mapTask header
#include "singleLevelTask.h"     // Include your singleLevelTask header
#include "twoLevelTask.h"        // Include your twoLevelTask header

using namespace std;

class inputOutputManager {
public:
    // Function to determine task size from string representation (e.g., "10K", "2M")
    inline long long int taskSize(string s);

    // Allocate memory based on trace file for Task objects
    template<typename TaskType, typename AddressType = long long>
    void traceFileMemoryAllocationForTask(const string &fileName, vector<TaskType> &tasks, memoryManager &memoryManager);
};

#endif // INPUT_OUTPUT_MANAGER_H

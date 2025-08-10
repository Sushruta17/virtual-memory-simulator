#include "inputOutputManager.h"
using namespace std;

// Function to convert size string (e.g., "10K", "2M") to bytes
long long int inputOutputManager::taskSize(string s) {
 string str,pseudoString;
     pseudoString = s;
     s.pop_back();
     str = s.back();
    long long int returnSize;
 if(str=="K" || str == "k")
    {
        string numValue = pseudoString.substr(0,pseudoString.size()-2);
        returnSize = stoll(numValue,nullptr,10);
        return returnSize*1024;
    }
    else if(str=="M" || str == "m")
    {
      string numValue = pseudoString.substr(0,pseudoString.size()-2);
        returnSize = stoll(numValue,nullptr,10);
        return returnSize*1024*1024;  
    }
    else
    {
       string numValue = pseudoString.substr(0,pseudoString.size()-1); 
       returnSize = stoll(numValue,nullptr,10);
        return returnSize;
    }
}

template <typename TaskType, typename AddressType>
void inputOutputManager::traceFileMemoryAllocationForTask(
    const std::string& fileName,
    std::vector<TaskType>& tasks,
    memoryManager& memoryManager
) {
    std::fstream file(fileName, std::ios::in);
    if (!file.is_open()) {
        return;
    }

    std::string soloTask;
    while (std::getline(file, soloTask)) {
        std::stringstream ss(soloTask);
        std::vector<std::string> strValue;
        std::string str;
        while (std::getline(ss, str, ':')) {
            strValue.push_back(str);//got one input line in 3 parts
        }

        if (strValue.size() < 3) {
            continue; // invalid line format
        }

        std::string task = strValue[0];
        std::string address = strValue[1];
        std::string size = strValue[2];

        AddressType logicalAddress;
        if constexpr (std::is_same<AddressType, unsigned long long>::value) {
            logicalAddress = std::stoull(address, nullptr, 16);
        } else {
            logicalAddress = std::stoll(address, nullptr, 16);
        }

        long long reqSize = taskSize(size);
        long long taskIndex = std::stoll(task.substr(1), nullptr, 10);

        if (taskIndex >= static_cast<long long>(tasks.size())) {
            tasks.resize(taskIndex + 1);
        }

        tasks[taskIndex].memoryRequest(logicalAddress, reqSize);
    }

    file.close();
}

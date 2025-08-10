#include<iostream>
#include<string> //Header file is defined for string
#include<map> //This Header File is for CPP MAP
#include<vector> //This Header File is for CPP Vector
#include<fstream> // This Header File is for file function
#include<sstream>
#include<math.h>
#include<chrono> //This Header File is for execution time calculation
#include"config.h" // All the important related data is defined here
#include"memoryManager.h" //MemoryManager Header is added
#include"mapTask.h"//mapping Task class header is added
#include"singleLevelTask.h"//Single level Task class header is added
#include"twoLevelTask.h"//two level task class header is added
#include"performanceModule.cpp"//performance module is added
#include"inputOutputManager.cpp"//input output manager is added
#include "memoryUtil.h"//forFOrmatMemory


using namespace std;

memoryManager mManager;

//function for common operations for all task types
template<typename TaskType>
void executeTaskImplementation(const string& implementationName,inputOutputManager& IOManager,performanceModule& perfModule) {
    
    cout << "FOR " <<implementationName<<" Implementation of page Table" << endl;
    
    auto start = chrono::high_resolution_clock::now();
    vector<TaskType> tasks;
    
    //load tasks from trace file (configurable)
    IOManager.traceFileMemoryAllocationForTask(TRACE_FILE_PATH, tasks, mManager);
    
    //calculating performance metrics
    long long int pMemory = perfModule.getAllocatedPhysicalMemoryForTask(tasks);
    auto end = chrono::high_resolution_clock::now();
    auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
    
    //execution time and memory info
    cout << endl << "Total physical Memory: " << pMemory/1024 << "KB" << endl;
    cout << "Execution time: " << duration.count() << " microseconds" << endl;
    
    displayTaskStatistics(tasks, perfModule);
}

template<typename TaskType>
void displayTaskStatistics(vector<TaskType>& tasks, performanceModule& perfModule) {
    long long int totalPageHit = 0, totalPageMiss = 0, totalPageTableSize = 0;
    
    long long int i = 0;  // Task counter
    for(auto& task : tasks) {
        
        cout << "--------------------------------------" << endl;
        cout << "Task no: " << i++ << endl;
        cout << "Page table size: " << formatSize(task.pageTableSize()) << endl;
        cout << "Physical memory allocation: " << formatSize(task.physicalMemoryAllocationSize()) << endl;
        cout << "Page Hit: " << task.pageHit() << " Page Miss: " << task.pageMiss() << endl;
        
        totalPageTableSize += task.pageTableSize();
        totalPageHit += task.pageHit();
        totalPageMiss += task.pageMiss();
        
        cout << "--------------------------------------" << endl;
    }
    
    // Display summary statistics
    cout << "Available Physical Memory: " << formatSize(perfModule.getAvailableFreeSpace()) << endl;
    cout << "Total Page Hit: " << totalPageHit << endl;
    cout << "Total Page Miss: " << totalPageMiss << endl;
    cout << "Total Page Table Size: " << formatSize(totalPageTableSize) << endl;
    cout << "--------------------------------------" << endl;
}

int main() {
    inputOutputManager IOManager;
    performanceModule perfModule(mManager);
    
    cout << "=== Page Table Implementation Simulator ===" << endl;
    cout << "Press " << MAP_IMPLEMENTATION << " For map implementation" << endl;
    cout << "Press " << SINGLE_LEVEL_IMPLEMENTATION << " For Single Level Page implementation" << endl;
    cout << "Press " << TWO_LEVEL_IMPLEMENTATION << " For Two Level Page implementation" << endl;
    
	int choice;
	while(true) {
		cout << "Enter your choice: ";
		cin >> choice;
		
		if(choice == 1 || choice == 2 || choice == 3) {
			cout << "Valid choice: " << choice << endl;
			break;
		} else {
			cout << "Invalid choice. Please enter 1, 2, or 3." << endl;
		}
	}


    
    // Execute based on user choice
    switch(choice) {
        case MAP_IMPLEMENTATION:
            executeTaskImplementation<mapTask>("mapTask", IOManager, perfModule);
            break;
            
        case SINGLE_LEVEL_IMPLEMENTATION:
            executeTaskImplementation<singleLevelTask>("singleLevelTask", IOManager, perfModule);
            break;
            
        case TWO_LEVEL_IMPLEMENTATION:
            executeTaskImplementation<twoLevelTask>("Two Level", IOManager, perfModule);
            break;
            
        default:
            cout << "Unexpected error occurred." << endl;
    }
    
}
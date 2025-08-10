#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <pthread.h>
#include <mutex>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <iomanip>
#include "config.h"
using namespace std;

struct threadArguments{
    int numTasks;
    ofstream* file;
    int maxId;
    int threadId;
};
pthread_mutex_t mutex_lock;

long long int getSectionMaxOffsetPages(long long int sectionStart) {
    // TO provide max number of pages between the Memory Sections
    if (sectionStart == TEXT_SECTION_START_ADDRESS)
        return 2500;
    else if (sectionStart == DATA_SECTION_START_ADDRESS)
        return 3500;
    else if (sectionStart == HEAP_SECTION_START_ADDRESS)
        return 3500;
    else if (sectionStart == SHARED_LIB_SECTION_START_ADDRESS)
        return 4000;
    else if (sectionStart == STACK_SECTION_START_ADDRESS)
        return 4000;
    else
        return 2048;
}


long long int generateAddresses(long long int sectionStart, bool isStack = false) {
    int maxPages = getSectionMaxOffsetPages(sectionStart);
    long long int offset = (rand() % maxPages) * PAGE_SIZE; // offset in bytes
    if (isStack) {
        return sectionStart - offset; // stack grows down
    }
    return sectionStart + offset;
}

int taskValue(int range) {
    return ((rand() % range) + 1); // 1..range
}

int reqSizeKB() {
    int random = (rand() % MAX_MEMORY_REQ) + 1;
    int  pageSizeInKb = PAGE_SIZE / 1024;
    return random * pageSizeInKb;              // multiples of 4 KB
}

string generateTrace(int maxId) {
    int taskId = taskValue(maxId);
    ostringstream trace;
    int sectionType = (rand() % 5) + 1;

    long long int address;
    switch(sectionType) {
        case 1:
            address = generateAddresses(TEXT_SECTION_START_ADDRESS, false);
            break;
        case 2:
            address = generateAddresses(DATA_SECTION_START_ADDRESS, false);
            break;
        case 3:
            address = generateAddresses(HEAP_SECTION_START_ADDRESS, false);
            break;
        case 4:
            address = generateAddresses(SHARED_LIB_SECTION_START_ADDRESS, false);
            break;
        default:
            address = generateAddresses(STACK_SECTION_START_ADDRESS, true);
            break;
    }

    trace << "T" << dec << taskId<< ":0x" << uppercase << hex<< setw(8)<<setfill('0') << address<<":" <<dec <<reqSizeKB() <<"KB";
    return trace.str();
}

void* traceThreadFunction(void* arg) {
    threadArguments* values = (threadArguments*)arg;
    srand(time(0) + values->threadId);
    std::ostringstream buffer;

    // Each thread generates its own data in memory first
    for (int i = 0; i < values->numTasks; i++) {
        buffer << generateTrace(values->maxId) << "\n";
    }

    // Write the chunk atomically under mutex
    pthread_mutex_lock(&mutex_lock);
    (*(values->file)) << buffer.str();
    pthread_mutex_unlock(&mutex_lock);
    return nullptr;
}

void mainTraceFile(const string &oFile, int numTasks, int numOfThreads, int maxId) {

    ofstream file(oFile);
    if (!file) {
        cerr << "Error opening file for writing.\n";
        return;
    }

    if (pthread_mutex_init(&mutex_lock, nullptr) != 0) {
        cerr << "Mutex initialization failed.\n";
        return;
    }

    vector<pthread_t> allThreads(numOfThreads);
    vector<threadArguments> threadArgument(numOfThreads);

    int tasksPerThread = numTasks / numOfThreads;
    int remainder = numTasks % numOfThreads;

    for (int i = 0; i < numOfThreads; i++) {
        int n = tasksPerThread + (i < remainder ? 1 : 0);
        threadArgument[i] = {n, &file, maxId,i};
        pthread_create(&allThreads[i], nullptr, traceThreadFunction, &threadArgument[i]);
    }

    for (int i = 0; i < numOfThreads; ++i) {
        pthread_join(allThreads[i], nullptr);
    }

    pthread_mutex_destroy(&mutex_lock);
    file.close();
}

int main()
{
	long long int inputSize;
	cout<<"Give the total number of trace file to be generated: "<<endl;
	cin>>inputSize;
    int numberOfThread,maxTaskNumber;
    cout<<"Give the number of Threads to be used: "<<endl;
    cin>>numberOfThread;
    cout<<"Give the maximum task number to be used: "<<endl;
    cin>>maxTaskNumber;
    string s = TRACE_FILE_NAME;
    mainTraceFile(s,inputSize,numberOfThread,maxTaskNumber);
}
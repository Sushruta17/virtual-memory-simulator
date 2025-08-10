#include "memoryUtil.h"
#include <sstream>

using namespace std;

string formatSize(long long bytes) {
    const long long MB = 1024*1024;
    const long long KB = 1024;

    long long mbPart = bytes/MB;
    long long remainder = bytes%MB;
    long long kbPart = remainder/KB;
    remainder = remainder%KB;

    std::ostringstream oss;
    bool needSpace = false;

    if (mbPart>0) {
        oss<<mbPart<<" MB";
        needSpace = true;
    }
    if (kbPart>0) {
        if (needSpace) oss << " ";
        oss <<kbPart<< " KB";
        needSpace = true;
    }
    if (remainder > 0 || !needSpace) {
        if (needSpace) oss << " ";
        oss << remainder << " Bytes";
    }
    return oss.str();
}

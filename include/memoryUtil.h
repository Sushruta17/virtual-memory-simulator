#ifndef MEMORY_UTIL_H
#define MEMORY_UTIL_H

#include <string>

// Converts bytes into human-readable form "X MB Y KB Z Bytes"
std::string formatSize(long long bytes);

#endif

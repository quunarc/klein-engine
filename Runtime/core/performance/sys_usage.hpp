#pragma once

#include <iostream>
#include <fstream>

namespace Klein::Vitals
{

inline int get_ram_usage(){
    std::ifstream statmFile("/proc/self/statm");
    if (!statmFile.is_open()) {
        return -1;
    }

    long long sizepages = 0;
    long long respages = 0;

    // first value is total virtual size pages, second value is resident pages
    if (statmFile >> sizepages >> respages) {
        long long page_size_bytes = sysconf(_SC_PAGESIZE);

        // convert to MB
        return (respages * page_size_bytes) / 1048576;
    }

    return -1;
}


}

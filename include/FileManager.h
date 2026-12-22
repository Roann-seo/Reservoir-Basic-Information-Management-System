#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include "ReservoirList.h"
#include "Reservoir.h"
#include <string>

class FileManager
{
public:
    static bool loadFromFile(ReservoirList& list, const std::string& filePath);
    static bool saveToFile(const ReservoirList& list, const std::string& filePath);
};
#endif
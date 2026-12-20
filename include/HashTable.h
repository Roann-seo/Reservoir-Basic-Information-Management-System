#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include "Reservoir.h"
#include <vector>

class HashTable {
public:
    void build(const std::vector<Reservoir>& data);
    Reservoir* find(int id);
};

#endif
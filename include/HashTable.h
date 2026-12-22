#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Reservoir.h"
#include <vector>
#include <list>

class HashTable {
public:
    void build(const std::vector<Reservoir>& data);
    int find(int id) const;
    void clear();

private:
    struct HashNode {
        int id;
        int index;
    };

    static const int TABLE_SIZE = 100;
    std::list<HashNode> buckets[TABLE_SIZE];

    int hashFunction(int id) const;
};

#endif

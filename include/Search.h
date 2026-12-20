#ifndef SEARCH_H
#define SEARCH_H

#include "Reservoir.h"
#include <vector>

int binarySearchByName(
    const std::vector<Reservoir>& data,
    const std::string& name
);

std::vector<int> binarySearchByBasin(
    const std::vector<Reservoir>& data,
    const std::string& basin
);

#endif
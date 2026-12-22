#ifndef SEARCH_H
#define SEARCH_H

#include "Reservoir.h"
#include <string>
#include <vector>

// 折半查找（按水库名称）：返回所有同名水库；未找到返回空 vector
std::vector<Reservoir> binarySearchByName(
    const std::vector<Reservoir>& data,
    const std::string& name
);

// 折半查找（按所属流域）：返回该流域全部水库；未找到返回空 vector
std::vector<Reservoir> binarySearchByBasin(
    const std::vector<Reservoir>& data,
    const std::string& basin
);

#endif

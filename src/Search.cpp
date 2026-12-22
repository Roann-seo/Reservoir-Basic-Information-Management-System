#include "Search.h"
#include <algorithm>

// 折半查找（按名称）：先按名称排序，再二分定位，返回所有同名水库
std::vector<Reservoir> binarySearchByName(const std::vector<Reservoir>& data,
                                          const std::string& name) {
    std::vector<Reservoir> result;

    // 1. 拷贝数据并按名称排序（折半查找要求有序）
    std::vector<Reservoir> sorted = data;
    std::sort(sorted.begin(), sorted.end(),
              [](const Reservoir& a, const Reservoir& b) { return a.name < b.name; });

    // 2. 二分查找第一个等于 name 的位置
    int left = 0;
    int right = static_cast<int>(sorted.size()) - 1;
    int first = -1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (sorted[mid].name == name) {
            first = mid;
            right = mid - 1;   // 继续向左找第一个匹配项
        } else if (sorted[mid].name < name) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    if (first == -1) {
        return result;
    }

    // 3. 收集所有同名元素
    for (int i = first; i < static_cast<int>(sorted.size()) && sorted[i].name == name; ++i) {
        result.push_back(sorted[i]);
    }
    return result;
}

// 折半查找（按流域）：先按流域排序，再二分定位，返回该流域全部水库
std::vector<Reservoir> binarySearchByBasin(const std::vector<Reservoir>& data,
                                           const std::string& basin) {
    std::vector<Reservoir> result;

    // 1. 拷贝数据并按流域排序
    std::vector<Reservoir> sorted = data;
    std::sort(sorted.begin(), sorted.end(),
              [](const Reservoir& a, const Reservoir& b) { return a.basin < b.basin; });

    // 2. 二分查找第一个等于 basin 的位置
    int left = 0;
    int right = static_cast<int>(sorted.size()) - 1;
    int first = -1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (sorted[mid].basin == basin) {
            first = mid;
            right = mid - 1;
        } else if (sorted[mid].basin < basin) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    if (first == -1) {
        return result;
    }

    // 3. 收集该流域全部元素
    for (int i = first; i < static_cast<int>(sorted.size()) && sorted[i].basin == basin; ++i) {
        result.push_back(sorted[i]);
    }
    return result;
}

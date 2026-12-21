#include "Search.h"
#include <algorithm>

// 按名称二分查找：返回排序副本中第一个匹配元素的下标；未找到返回 -1
int binarySearchByName(const std::vector<Reservoir>& data, const std::string& name) {
    // 1. 拷贝数据并按名称排序
    std::vector<Reservoir> sorted = data;
    std::sort(sorted.begin(), sorted.end(), [](const Reservoir& a, const Reservoir& b) {
        return a.name < b.name;
    });

    // 2. 二分查找第一个等于 name 的位置
    int left = 0;
    int right = static_cast<int>(sorted.size()) - 1;
    int found = -1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (sorted[mid].name == name) {
            found = mid;
            right = mid - 1; // 继续向左找第一个匹配项
        } else if (sorted[mid].name < name) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    return found;
}

// 按流域查找：返回排序副本中所有匹配元素的下标；未找到返回空 vector
std::vector<int> binarySearchByBasin(const std::vector<Reservoir>& data,
                                        const std::string& basin) {
    std::vector<int> result;

    // 1. 拷贝数据并按流域排序
    std::vector<Reservoir> sorted = data;
    std::sort(sorted.begin(), sorted.end(), [](const Reservoir& a, const Reservoir& b) {
        return a.basin < b.basin;
    });

    // 2. 二分查找第一个等于 basin 的位置
    int left = 0;
    int right = static_cast<int>(sorted.size()) - 1;
    int firstPos = -1;

    while (left <= right) {
        int mid = left + (right - left) / 2;

        if (sorted[mid].basin == basin) {
            firstPos = mid;
            right = mid - 1;
        } else if (sorted[mid].basin < basin) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    if (firstPos == -1) {
        return result;
    }

    // 3. 向左扩展，找到第一个相同流域
    int l = firstPos;
    while (l >= 0 && sorted[l].basin == basin) {
        --l;
    }
    ++l;

    // 4. 向右扩展，找到最后一个相同流域
    int r = firstPos;
    while (r < static_cast<int>(sorted.size()) &&
            sorted[r].basin == basin) {
        ++r;
    }
    --r;

    // 5. 收集排序副本中的下标
    for (int i = l; i <= r; ++i) {
        result.push_back(i);
    }

    return result;
}


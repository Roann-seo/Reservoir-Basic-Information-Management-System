#include <iostream>
#include <vector>
#include "ReservoirList.h"
#include "HashTable.h"
#include "Search.h"
#include "Sort.h"

// 独立测试程序：验证顺序表、哈希查找、折半查找、排序各模块
int main() {
    ReservoirList list;

    list.add({1001, "青山水库", "长江流域", 12000.0, 110.5, 105.0, 80.0, 1998});
    list.add({1002, "白河水库", "黄河流域", 8500.0, 96.2, 90.0, 65.5, 2005});
    list.add({1003, "青山水库", "长江流域", 9800.0, 102.0, 98.5, 72.0, 2010});
    list.add({1004, "丹江口水库", "长江流域", 33900.0, 157.0, 145.0, 120.0, 1974});
    list.add({1005, "密云水库", "海河流域", 4375.0, 160.0, 147.0, 120.0, 1960});
    list.add({1006, "新安江水库", "钱塘江流域", 22000.0, 108.0, 100.0, 75.0, 1959});
    list.add({1007, "白河水库", "黄河流域", 6200.0, 88.0, 82.0, 60.0, 2015});
    list.add({1008, "三峡水库", "长江流域", 39300.0, 175.0, 145.0, 145.0, 2006});

    // 转为 vector
    std::vector<Reservoir> data;
    for (int i = 0; i < list.size(); ++i) {
        data.push_back(list.at(i));
    }

    // 哈希查找（按编号）
    HashTable table;
    table.build(data);
    int idx = table.find(1004);
    if (idx >= 0)
        std::cout << "哈希查找编号 1004 -> " << data[idx].name << std::endl;
    else
        std::cout << "哈希查找未找到 1004" << std::endl;

    // 折半查找（按名称）
    std::vector<Reservoir> byName = binarySearchByName(data, "青山水库");
    std::cout << "折半查找「青山水库」匹配：" << byName.size() << " 座" << std::endl;

    // 折半查找（按流域）
    std::vector<Reservoir> byBasin = binarySearchByBasin(data, "长江流域");
    std::cout << "折半查找「长江流域」匹配：" << byBasin.size() << " 座" << std::endl;

    // 快速排序（按总库容降序）
    std::vector<Reservoir> byCapacity = data;
    quickSortByCapacity(byCapacity);
    std::cout << "快排降序后库容：";
    for (const auto& r : byCapacity) std::cout << r.totalCapacity << " ";
    std::cout << std::endl;

    // 归并排序（按建成年份升序）
    std::vector<Reservoir> byYear = data;
    mergeSortByYear(byYear);
    std::cout << "归并升序后年份：";
    for (const auto& r : byYear) std::cout << r.buildYear << " ";
    std::cout << std::endl;

    return 0;
}

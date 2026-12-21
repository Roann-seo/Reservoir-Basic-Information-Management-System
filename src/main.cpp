#include <iostream>
#include "ReservoirList.h"
#include "Search.h"
#include <vector>
#include <algorithm>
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

    // 编号查询
    Reservoir* r = list.findById(1004);
    if (r != nullptr) {
        std::cout << "找到编号：" << r->id
                    << "，名称：" << r->name << std::endl;
    } else {
        std::cout << "未找到编号 1004" << std::endl;
    }

    if (list.findById(9999) == nullptr) {
        std::cout << "编号 9999 不存在" << std::endl;
    }

    // 转为 vector，供二分查找使用
    std::vector<Reservoir> data;
    for (int i = 0; i < list.size(); ++i) {
        data.push_back(list.at(i));
    }

    // 名称查询
    int nameIndex = binarySearchByName(data, "青山水库");
    std::cout << "青山水库排序后下标：" << nameIndex << std::endl;

    if (binarySearchByName(data, "不存在水库") == -1) {
        std::cout << "不存在的水库名称查询成功" << std::endl;
    }

    // 流域查询
    std::vector<int> basinIndexes =
        binarySearchByBasin(data, "长江流域");

    std::cout << "长江流域匹配下标：";
    for (int index : basinIndexes) {
        std::cout << index << " ";
    }
    std::cout << std::endl;

    return 0;
}

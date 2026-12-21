
#ifndef RESERVOIR_H
#define RESERVOIR_H

#include <string>

struct Reservoir {
public:
    int id;                      // 水库编号
    std::string name;            // 水库名称
    std::string basin;           // 所属流域
    double totalCapacity;        // 总库容
    double floodLimitLevel;      // 汛限水位
    double normalLevel;          // 正常蓄水位
    double deadLevel;             // 死水位
    int buildYear;               // 建成年份
};

#endif
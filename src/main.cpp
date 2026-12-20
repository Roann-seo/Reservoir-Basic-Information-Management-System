#include <iostream>
#include "ReservoirList.h"
#include <windows.h>
using namespace std;

void printList(const ReservoirList& list) {
    cout << "当前水库数量：" << list.size() << endl;

    for (int i = 0; i < list.size(); i++) {
        const Reservoir& r = list.at(i);

        cout << "编号：" << r.id
            << "，名称：" << r.name
            << "，流域：" << r.basin
            << "，总库容：" << r.totalCapacity
            << "，汛限水位：" << r.floodLimitLevel
            << "，正常蓄水位：" << r.normalLevel
            << "，死水位：" << r.deadLevel
            << "，建成年份：" << r.buildYear
            << endl;
    }

    cout << "----------------------------" << endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
    ReservoirList list;

    Reservoir r1;
    r1.id = 1001;
    r1.name = "丹江口水库";
    r1.basin = "汉江流域";
    r1.totalCapacity = 339.1;
    r1.floodLimitLevel = 157.0;
    r1.normalLevel = 170.0;
    r1.deadLevel = 140.0;
    r1.buildYear = 1973;

    Reservoir r2;
    r2.id = 1002;
    r2.name = "白龟山水库";
    r2.basin = "淮河流域";
    r2.totalCapacity = 7.31;
    r2.floodLimitLevel = 98.0;
    r2.normalLevel = 103.0;
    r2.deadLevel = 90.0;
    r2.buildYear = 1951;

    cout << "【测试1】新增两条水库" << endl;
    cout << "添加1001：" << (list.add(r1) ? "成功" : "失败") << endl;
    cout << "添加1002：" << (list.add(r2) ? "成功" : "失败") << endl;
    printList(list);

    cout << "【测试2】添加重复编号1001" << endl;
    cout << "添加结果：" << (list.add(r1) ? "成功" : "失败") << endl;
    printList(list);

    cout << "【测试3】修改1001的信息" << endl;
    Reservoir newR1 = r1;
    newR1.name = "丹江口水利枢纽";
    newR1.totalCapacity = 339.1;

    cout << "修改结果："
        << (list.update(1001, newR1) ? "成功" : "失败")
        << endl;
    printList(list);

    cout << "【测试4】把1001修改成已存在的编号1002" << endl;
    Reservoir repeatR;
    repeatR.id = 1002;
    repeatR.name = "错误数据";
    repeatR.basin = "测试流域";

    cout << "修改结果："
        << (list.update(1001, repeatR) ? "成功" : "失败")
        << endl;
    printList(list);

    cout << "【测试5】删除编号1002" << endl;
    cout << "删除结果："
        << (list.remove(1002) ? "成功" : "失败")
        << endl;
    printList(list);

    cout << "【测试6】删除不存在的编号9999" << endl;
    cout << "删除结果："
        << (list.remove(9999) ? "成功" : "失败")
        << endl;
    printList(list);

    cout << "【测试7】清空列表" << endl;
    list.clear();
    printList(list);

    return 0;
}

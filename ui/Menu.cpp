#include "Menu.h"
#include <iostream>
#include <limits>
#include <vector>
#include <string>
#include "HashTable.h"
vector<int> binarySearchByName(const ReservoirList& list, string name);
vector<int> binarySearchByBasin(const ReservoirList& list, string basin);
using namespace std;
void showMainMenu()
{
    cout << "=============================================\n";
    cout << "      水库基础信息管理系统\n";
    cout << "=============================================\n";
    cout << "1. 添加水库信息\n";
    cout << "2. 显示全部水库\n";
    cout << "3. 按编号查询水库\n";
    cout << "4. 修改水库信息\n";
    cout << "5. 删除水库信息\n";
    cout << "6. 按名称查询水库\n";
    cout << "7. 按流域查询水库\n";
    cout << "0. 退出系统\n";
    cout << "=============================================\n";
    cout << "请输入操作编号：";
}

Reservoir inputReservoir()
{
    Reservoir r{};
    // 编号
    cout << "请输入水库编号：";
    cin >> r.id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    // 名称
    cout << "请输入水库名称：";
    getline(cin, r.name);
    // 所属流域
    cout << "请输入所属流域：";
    getline(cin, r.basin);
    cout << "请输入总库容：";
    cin >> r.totalCapacity;
    cout << "请输入汛限水位：";
    cin >> r.floodLimitLevel;
    cout << "请输入正常蓄水位：";
    cin >> r.normalLevel;
    cout << "请输入死水位：";
    cin >> r.deadLevel;
    cout << "请输入建成年份：";
    cin >> r.buildYear;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return r;
}
void printReservoir(const Reservoir& r)
{
    cout << "----------------------------------------\n";
    cout << "编号：" << r.id << "\n";
    cout << "名称：" << r.name << "\n";
    cout << "流域：" << r.basin << "\n";
    cout << "总库容：" << r.totalCapacity << "\n";
    cout << "汛限水位：" << r.floodLimitLevel << "\n";
    cout << "正常蓄水位：" << r.normalLevel << "\n";
    cout << "死水位：" << r.deadLevel << "\n";
    cout << "建成年份：" << r.buildYear << "\n";
    cout << "----------------------------------------\n";
}
void doAdd(ReservoirList& list)
{
    Reservoir r = inputReservoir();
    bool ok = list.add(r);
    if (ok)
        cout << "✅ 添加成功！\n";
    else
        cout << "❌ 添加失败（编号重复或列表已满）\n";
}
void doShowAll(ReservoirList& list)
{
    if (list.size() == 0)
    {
        cout << "暂无水库数据\n";
        return;
    }
    for (int i = 0; i < list.size(); ++i)
    {
        const Reservoir* p = &list.at(i);
        printReservoir(*p);
    }
}
void doQueryById(ReservoirList& list, HashTable& ht)
{
    int id;
    cout << "请输入要查询的水库编号：";
    cin >> id;
    int idx = ht.find(id);
    if (idx == -1)
    {
        cout << "未找到该编号水库\n";
        return;
    }
    const Reservoir* p = &list.at(idx);
    printReservoir(*p);
}
void doUpdate(ReservoirList& list)
{
    int id;
    cout << "请输入要修改的水库编号：";
    cin >> id;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    Reservoir newData = inputReservoir();
    bool ok = list.update(id, newData);
    if (ok)
        cout << "✅ 修改成功！\n";
    else
        cout << "❌ 修改失败，不存在该编号\n";
}
void doDelete(ReservoirList& list)
{
    int id;
    cout << "请输入要删除的水库编号：";
    cin >> id;
    bool ok = list.remove(id);
    if (ok)
        cout << "✅ 删除成功！\n";
    else
        cout << "❌ 删除失败，不存在该编号\n";
}
void doQueryByName(ReservoirList& list)
{
    string name;
    cout << "请输入水库名称：";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, name);

    vector<int> res = binarySearchByName(list, name);
    if (res.empty())
    {
        cout << "未找到匹配名称的水库！\n";
        return;
    }
    for (int i : res)
    {
        const Reservoir& r = list.at(i);
        printReservoir(r);
    }
}

void doQueryByBasin(ReservoirList& list)
{
    string basin;
    cout << "请输入所属流域：";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    getline(cin, basin);

    vector<int> res = binarySearchByBasin(list, basin);
    if (res.empty())
    {
        cout << "未找到该流域的水库！\n";
        return;
    }
    for (int i : res)
    {
        const Reservoir& r = list.at(i);
        printReservoir(r);
    }
}


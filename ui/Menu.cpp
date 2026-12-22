#include "Menu.h"
#include "HashTable.h"
#include "Search.h"
#include "Sort.h"
#include <iostream>
#include <limits>
#include <vector>
#include <fstream>
#include <map>

using namespace std;

// ---------- 输入辅助 ----------
static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

static int readInt(const string& prompt) {
    int v;
    while (true) {
        cout << prompt;
        if (cin >> v) { clearInput(); return v; }
        clearInput();
        cout << "输入无效，请输入整数。\n";
    }
}

static double readDouble(const string& prompt) {
    double v;
    while (true) {
        cout << prompt;
        if (cin >> v) { clearInput(); return v; }
        clearInput();
        cout << "输入无效，请输入数字。\n";
    }
}

static string readLine(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

// ---------- 列表 -> vector 转换 ----------
static vector<Reservoir> toVector(const ReservoirList& list) {
    vector<Reservoir> v;
    v.reserve(list.size());
    for (int i = 0; i < list.size(); ++i) {
        v.push_back(list.at(i));
    }
    return v;
}

// ---------- 登录 ----------
bool login(Role& role) {
    // 预置账号（答辩演示用）：
    //   管理员：admin / admin123
    //   普通查看者：viewer / viewer123
    const string ADMIN_USER = "admin";
    const string ADMIN_PASS = "admin123";
    const string VIEWER_USER = "viewer";
    const string VIEWER_PASS = "viewer123";

    cout << "===== 水库基础信息管理系统 登录 =====\n";
    for (int attempt = 0; attempt < 3; ++attempt) {
        string user = readLine("用户名：");
        string pass = readLine("密码：");
        if (user == ADMIN_USER && pass == ADMIN_PASS) {
            cout << "✅ 管理员登录成功！\n\n";
            role = Role::ADMIN;
            return true;
        }
        if (user == VIEWER_USER && pass == VIEWER_PASS) {
            cout << "✅ 普通查看者登录成功！\n\n";
            role = Role::VIEWER;
            return true;
        }
        cout << "❌ 用户名或密码错误，剩余尝试次数：" << (2 - attempt) << "\n\n";
    }
    return false;
}

// ---------- 菜单 ----------
void showMainMenu() {
    cout << "========================================\n";
    cout << "        水库基础信息管理系统\n";
    cout << "========================================\n";
    cout << "1.  添加水库信息\n";
    cout << "2.  显示全部水库\n";
    cout << "3.  按编号查询（哈希查找）\n";
    cout << "4.  按名称查询（折半查找）\n";
    cout << "5.  按流域查询（折半查找）\n";
    cout << "6.  修改水库信息\n";
    cout << "7.  删除水库信息\n";
    cout << "8.  按总库容降序排序（快速排序）\n";
    cout << "9.  按建成年份升序排序（归并排序）\n";
    cout << "10. 输出流域报表（导出文件）\n";
    cout << "11. 统计信息\n";
    cout << "12. 汛限水位预警筛选\n";
    cout << "0.  退出并保存\n";
    cout << "========================================\n";
    cout << "请输入操作编号：";
}

// ---------- 录入 ----------
Reservoir inputReservoir(bool promptId) {
    Reservoir r{};
    if (promptId) {
        r.id = readInt("请输入水库编号：");
    }
    r.name = readLine("请输入水库名称：");
    r.basin = readLine("请输入所属流域：");
    r.totalCapacity = readDouble("请输入总库容（亿立方米）：");
    r.floodLimitLevel = readDouble("请输入汛限水位（米）：");
    r.normalLevel = readDouble("请输入正常蓄水位（米）：");
    r.deadLevel = readDouble("请输入死水位（米）：");
    r.buildYear = readInt("请输入建成年份：");
    return r;
}

// ---------- 打印 ----------
void printReservoir(const Reservoir& r) {
    cout << "----------------------------------------\n";
    cout << "编号：" << r.id << "\n";
    cout << "名称：" << r.name << "\n";
    cout << "流域：" << r.basin << "\n";
    cout << "总库容：" << r.totalCapacity << " 亿立方米\n";
    cout << "汛限水位：" << r.floodLimitLevel << " 米\n";
    cout << "正常蓄水位：" << r.normalLevel << " 米\n";
    cout << "死水位：" << r.deadLevel << " 米\n";
    cout << "建成年份：" << r.buildYear << "\n";
    cout << "----------------------------------------\n";
}

// ---------- 添加 ----------
void doAdd(ReservoirList& list) {
    Reservoir r = inputReservoir();
    if (list.add(r))
        cout << "✅ 添加成功！\n";
    else
        cout << "❌ 添加失败（编号重复）\n";
}

// ---------- 显示全部 ----------
void doShowAll(ReservoirList& list) {
    if (list.size() == 0) {
        cout << "暂无水库数据\n";
        return;
    }
    for (int i = 0; i < list.size(); ++i) {
        printReservoir(list.at(i));
    }
    cout << "共 " << list.size() << " 座水库\n";
}

// ---------- 按编号查询（哈希查找） ----------
void doQueryById(ReservoirList& list) {
    int id = readInt("请输入要查询的水库编号：");

    vector<Reservoir> data = toVector(list);
    HashTable table;
    table.build(data);
    int idx = table.find(id);   // 哈希查找

    if (idx >= 0)
        printReservoir(data[idx]);
    else
        cout << "未找到编号为 " << id << " 的水库\n";
}

// ---------- 按名称查询（折半查找） ----------
void doQueryByName(ReservoirList& list) {
    string name = readLine("请输入要查询的水库名称：");
    vector<Reservoir> data = toVector(list);
    vector<Reservoir> result = binarySearchByName(data, name);   // 折半查找

    if (result.empty()) {
        cout << "未找到名称为「" << name << "」的水库\n";
        return;
    }
    for (const Reservoir& r : result) {
        printReservoir(r);
    }
    cout << "共找到 " << result.size() << " 座同名水库\n";
}

// ---------- 按流域查询（折半查找） ----------
void doQueryByBasin(ReservoirList& list) {
    string basin = readLine("请输入要查询的所属流域：");
    vector<Reservoir> data = toVector(list);
    vector<Reservoir> result = binarySearchByBasin(data, basin); // 折半查找

    if (result.empty()) {
        cout << "未找到属于「" << basin << "」的水库\n";
        return;
    }
    for (const Reservoir& r : result) {
        printReservoir(r);
    }
    cout << "「" << basin << "」共 " << result.size() << " 座水库\n";
}

// ---------- 修改 ----------
void doUpdate(ReservoirList& list) {
    int id = readInt("请输入要修改的水库编号：");
    if (list.findById(id) == nullptr) {
        cout << "❌ 修改失败，不存在该编号\n";
        return;
    }
    cout << "请重新输入该水库的完整信息：\n";
    Reservoir newData = inputReservoir(false);
    newData.id = id;   // 编号为主键，保持不变

    if (list.update(id, newData))
        cout << "✅ 修改成功！\n";
    else
        cout << "❌ 修改失败\n";
}

// ---------- 删除 ----------
void doDelete(ReservoirList& list) {
    int id = readInt("请输入要删除的水库编号：");
    if (list.remove(id))
        cout << "✅ 删除成功！\n";
    else
        cout << "❌ 删除失败，不存在该编号\n";
}

// ---------- 按总库容降序排序（快速排序） ----------
void doSortByCapacity(ReservoirList& list) {
    if (list.size() == 0) {
        cout << "暂无水库数据\n";
        return;
    }
    vector<Reservoir> data = toVector(list);
    quickSortByCapacity(data);   // 快速排序（降序）

    cout << "按总库容降序排序结果（快速排序）：\n";
    for (const Reservoir& r : data) {
        printReservoir(r);
    }
}

// ---------- 按建成年份升序排序（归并排序） ----------
void doSortByYear(ReservoirList& list) {
    if (list.size() == 0) {
        cout << "暂无水库数据\n";
        return;
    }
    vector<Reservoir> data = toVector(list);
    mergeSortByYear(data);   // 归并排序（升序）

    cout << "按建成年份升序排序结果（归并排序）：\n";
    for (const Reservoir& r : data) {
        printReservoir(r);
    }
}

// ---------- 输出流域报表（导出文件） ----------
void doReportByBasin(ReservoirList& list) {
    string basin = readLine("请输入要生成报表的流域：");
    vector<Reservoir> data = toVector(list);
    vector<Reservoir> result = binarySearchByBasin(data, basin);

    if (result.empty()) {
        cout << "未找到属于「" << basin << "」的水库，无法生成报表\n";
        return;
    }

    // 屏幕输出
    cout << "====== 「" << basin << "」水库报表 ======\n";
    for (const Reservoir& r : result) {
        printReservoir(r);
    }

    // 导出到文本文件
    string filename = "report_" + basin + ".txt";
    ofstream fout(filename);
    if (!fout.is_open()) {
        cout << "❌ 无法创建报表文件 " << filename << "\n";
        return;
    }
    fout << "====== " << basin << " 水库报表 ======\n\n";
    for (const Reservoir& r : result) {
        fout << "编号：" << r.id << "\n"
             << "名称：" << r.name << "\n"
             << "所属流域：" << r.basin << "\n"
             << "总库容：" << r.totalCapacity << " 亿立方米\n"
             << "汛限水位：" << r.floodLimitLevel << " 米\n"
             << "正常蓄水位：" << r.normalLevel << " 米\n"
             << "死水位：" << r.deadLevel << " 米\n"
             << "建成年份：" << r.buildYear << "\n"
             << "----------------------------------------\n";
    }
    fout.close();
    cout << "✅ 报表已导出至文件：" << filename << "\n";
}

// ---------- 简单统计 ----------
void doStatistics(const ReservoirList& list) {
    if (list.size() == 0) {
        cout << "暂无水库数据\n";
        return;
    }

    map<string, int> basinCount;   // 各流域水库数量
    int big = 0, medium = 0, small = 0;

    for (int i = 0; i < list.size(); ++i) {
        const Reservoir& r = list.at(i);
        basinCount[r.basin]++;

        // 按总库容分类（单位：亿立方米）
        if (r.totalCapacity >= 1.0) big++;           // 大型：>= 1 亿立方米
        else if (r.totalCapacity >= 0.1) medium++;   // 中型：0.1 ~ 1 亿立方米
        else small++;                                // 小型：< 0.1 亿立方米
    }

    cout << "====== 统计信息 ======\n";
    cout << "水库总数：" << list.size() << " 座\n\n";

    cout << "【各流域水库数量】\n";
    for (const auto& kv : basinCount) {
        cout << "  " << kv.first << "：" << kv.second << " 座\n";
    }

    cout << "\n【按总库容分类】\n";
    cout << "  大型水库（>= 1 亿立方米）：" << big << " 座\n";
    cout << "  中型水库（0.1 ~ 1 亿立方米）：" << medium << " 座\n";
    cout << "  小型水库（< 0.1 亿立方米）：" << small << " 座\n";
}

// ---------- 汛限水位预警筛选 ----------
void doFloodWarning(const ReservoirList& list) {
    if (list.size() == 0) {
        cout << "暂无水库数据\n";
        return;
    }

    double current = readDouble("请输入当前水位（米）：");
    cout << "汛限水位 <= " << current << " 米的水库（达到警戒条件）：\n\n";

    int cnt = 0;
    for (int i = 0; i < list.size(); ++i) {
        const Reservoir& r = list.at(i);
        if (current >= r.floodLimitLevel) {
            printReservoir(r);
            ++cnt;
        }
    }
    if (cnt == 0)
        cout << "✅ 当前没有达到警戒条件的水库\n";
    else
        cout << "共 " << cnt << " 座水库达到警戒条件\n";
}

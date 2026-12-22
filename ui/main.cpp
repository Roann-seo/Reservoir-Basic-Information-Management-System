#include "Menu.h"
#include "FileManager.h"
#include <iostream>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

const string DATA_FILE = "data/reservoirs.txt";

int main() {
#ifdef _WIN32
    // 将控制台输入、输出都设为 UTF-8，保证中文正常显示与输入
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    // 1. 简单登录（区分管理员/普通查看者权限）
    Role role;
    if (!login(role)) {
        cout << "登录失败次数过多，程序退出。\n";
        return 0;
    }
    if (role == Role::ADMIN)
        cout << "当前权限：管理员（可增删改查）\n\n";
    else
        cout << "当前权限：普通查看者（只能查询/查看）\n\n";

    // 2. 从文件加载数据
    ReservoirList list;
    FileManager::loadFromFile(list, DATA_FILE);

    int op;
    while (true) {
        showMainMenu();
        while (!(cin >> op)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入无效，请输入编号：";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        bool isAdmin = (role == Role::ADMIN);

        switch (op) {
        case 1:
            if (isAdmin) doAdd(list); else cout << "❌ 权限不足：普通查看者不能添加\n";
            break;
        case 2:
            doShowAll(list);
            break;
        case 3:
            doQueryById(list,ht);
            break;
        case 4:
            doQueryByName(list);
            break;
        case 5:
            doQueryByBasin(list);
            break;
        case 6:
            if (isAdmin) doUpdate(list); else cout << "❌ 权限不足：普通查看者不能修改\n";
            break;
        case 7:
            if (isAdmin) doDelete(list); else cout << "❌ 权限不足：普通查看者不能删除\n";
            break;
        case 8:
            doSortByCapacity(list);
            break;
        case 9:
            doSortByYear(list);
            break;
        case 10:
            doReportByBasin(list);
            break;
        case 11:
            doStatistics(list);
            break;
        case 12:
            doFloodWarning(list);
            break;
        case 0:
            FileManager::saveToFile(list, DATA_FILE);
            cout << "数据已保存，退出系统。\n";
            return 0;
        default:
            cout << "⚠️ 操作无效，请重新输入\n";
            break;
        }
        cout << "\n";
    }
}

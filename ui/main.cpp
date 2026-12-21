#include "Menu.h"
#include <iostream>
using namespace std;

int main()
{
    ReservoirList list;
    int op;

    while (true)
    {
        showMainMenu();
        cin >> op;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (op)
        {
        case 1:
            doAdd(list);
            break;
        case 2:
            doShowAll(list);
            break;
        case 3:
            doQueryById(list);
            break;
        case 4:
            doUpdate(list);
            break;
        case 5:
            doDelete(list);
            break;
        case 0:
            cout << "退出系统\n";
            return 0;
        default:
            cout << "⚠️ 操作无效，请重新输入\n";
            break;
        }
        cout << "\n";
    }
}

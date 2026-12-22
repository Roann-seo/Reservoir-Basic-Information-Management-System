#include "Menu.h"
#include <iostream>
#include "ReservoirList.h"
#include "HashTable.h"
using namespace std;

int main()
{
    ReservoirList list;
    HashTable ht;
    int op;

    while (true)
    {
        showMainMenu();
        cin >> op;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (op)
        {
        case 1:
            doAdd(list,ht);
            break;
        case 2:
            doShowAll(list);
            break;
        case 3:
            doQueryById(list,ht);
            break;
        case 4:
            doUpdate(list);
            break;
        case 5:
            doDelete(list,ht);
            break;
        case 6: 
            doQueryByName(list); 
            break;
        case 7:
            doQueryByBasin(list);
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

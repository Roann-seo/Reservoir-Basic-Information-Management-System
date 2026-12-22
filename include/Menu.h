#ifndef MENU_H
#define MENU_H
#include "ReservoirList.h"
#include "HashTable.h"
// 显示主菜单
void showMainMenu();
// 录入一条水库信息，返回填好的 Reservoir
Reservoir inputReservoir();
// 打印单条水库信息（统一输出函数）
void printReservoir(const Reservoir& r);
// 菜单业务函数
void doAdd(ReservoirList& list, HashTable& ht);
void doShowAll(ReservoirList& list);
void doQueryById(ReservoirList& list, HashTable& ht);
void doUpdate(ReservoirList& list);
void doDelete(ReservoirList& list, HashTable& ht);
void doQueryByName(ReservoirList& list);
void doQueryByBasin(ReservoirList& list);
#endif

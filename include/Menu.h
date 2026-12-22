#ifndef MENU_H
#define MENU_H

#include "ReservoirList.h"

// 权限角色：管理员拥有全部权限，普通查看者只能查询/查看（无增删改权限）
enum class Role { ADMIN, VIEWER };

// 显示主菜单
void showMainMenu();

// 简单登录：成功返回 true 并通过 role 传出角色
bool login(Role& role);

// 录入一个水库信息；promptId 为 false 时不询问编号（修改时保持原编号）
Reservoir inputReservoir(bool promptId = true);

// 打印单个水库信息（统一输出格式）
void printReservoir(const Reservoir& r);

// 菜单业务操作
void doAdd(ReservoirList& list);              // 添加
void doShowAll(ReservoirList& list);          // 显示全部
void doQueryById(ReservoirList& list);        // 按编号查询（哈希查找）
void doQueryByName(ReservoirList& list);      // 按名称查询（折半查找）
void doQueryByBasin(ReservoirList& list);     // 按流域查询（折半查找）
void doUpdate(ReservoirList& list);           // 修改
void doDelete(ReservoirList& list);           // 删除
void doSortByCapacity(ReservoirList& list);   // 按总库容降序（快速排序）
void doSortByYear(ReservoirList& list);       // 按建成年份升序（归并排序）
void doReportByBasin(ReservoirList& list);    // 输出流域报表并导出文件
void doStatistics(const ReservoirList& list); // 简单统计
void doFloodWarning(const ReservoirList& list); // 汛限水位预警筛选

#endif

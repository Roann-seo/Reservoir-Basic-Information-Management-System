#include "FileManager.h"
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using namespace std;

static bool splitLine(const string& line, string fields[8])
{
    int idx = 0;
    stringstream ss(line);
    string item;
    while (getline(ss, item, '|') && idx < 8)
    {
        fields[idx++] = item;
    }
    return idx == 8;
}

bool FileManager::loadFromFile(ReservoirList& list, const std::string& filePath)
{
    ifstream fin(filePath);
    if (!fin.is_open())
    {
        cout << "提示：文件 " << filePath << " 不存在，使用空数据。\n";
        return false;
    }

    string line;
    while (getline(fin, line))
    {
        if (line.empty()) continue;

        string f[8];
        if (!splitLine(line, f))
        {
            cout << "跳过格式错误行：" << line << "\n";
            continue;
        }

        Reservoir r;
        r.id = f[0];
        r.name = f[1];
        r.basin = f[2];
        r.capacity = stod(f[3]);
        r.waterLevel = stod(f[4]);
        r.maxLevel = stod(f[5]);
        r.floodLimit = stod(f[6]);
        r.buildYear = stoi(f[7]);

        list.add(r);
    }
    fin.close();
    return true;
}

bool FileManager::saveToFile(const ReservoirList& list, const std::string& filePath)
{
    ofstream fout(filePath);
    if (!fout.is_open())
    {
        cout << "保存失败：无法打开文件 " << filePath << "\n";
        return false;
    }

    int cnt = list.size();
    for (int i = 0; i < cnt; ++i)
    {
        Reservoir r = list.get(i);
        fout << r.id << "|"
            << r.name << "|"
            << r.basin << "|"
            << r.capacity << "|"
            << r.waterLevel << "|"
            << r.maxLevel << "|"
            << r.floodLimit << "|"
            << r.buildYear << "\n";
    }
    fout.close();
    return true;
}
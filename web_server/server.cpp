// web_server/server.cpp
// 用 Winsock 手写的极简 HTTP 服务，不依赖任何第三方库
// 编译：和 src 下各 .cpp 一起编译，链接 ws2_32.lib

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#pragma comment(lib, "ws2_32.lib")

#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <cstdlib>

#include "Reservoir.h"
#include "ReservoirList.h"
#include "HashTable.h"
#include "Search.h"
#include "Sort.h"
#include "FileManager.h"

static ReservoirList g_list;
static HashTable g_hash;
static std::string g_dataPath = "data\\reservoirs.txt";
static std::string g_webRoot = "web_frontend";

// ==================== 小工具 ====================

static std::string numToStr(double v)
{
    std::ostringstream oss;
    oss << std::setprecision(12) << v;
    return oss.str();
}

static std::string jsonEscape(const std::string& s)
{
    std::string out;
    for (size_t i = 0; i < s.size(); ++i)
    {
        char c = s[i];
        if (c == '"' || c == '\\') { out.push_back('\\'); out.push_back(c); }
        else if (c == '\n') out += "\\n";
        else if (c == '\r') out += "\\r";
        else if (c == '\t') out += "\\t";
        else out.push_back(c);
    }
    return out;
}

// 单个水库 -> JSON 对象
static std::string oneToJson(const Reservoir& r)
{
    std::string s = "{";
    s += "\"id\":" + std::to_string(r.id) + ",";
    s += "\"name\":\"" + jsonEscape(r.name) + "\",";
    s += "\"basin\":\"" + jsonEscape(r.basin) + "\",";
    s += "\"capacity\":" + numToStr(r.totalCapacity) + ",";
    s += "\"floodLimit\":" + numToStr(r.floodLimitLevel) + ",";
    s += "\"normalWater\":" + numToStr(r.normalLevel) + ",";
    s += "\"deadWater\":" + numToStr(r.deadLevel) + ",";
    s += "\"buildYear\":" + std::to_string(r.buildYear);
    s += "}";
    return s;
}

static std::string arrayToJson(const std::vector<Reservoir>& v)
{
    std::string s = "[";
    for (size_t i = 0; i < v.size(); ++i)
    {
        if (i > 0) s += ",";
        s += oneToJson(v[i]);
    }
    s += "]";
    return s;
}

static std::string okJson(const std::string& msg)
{
    return "{\"code\":0,\"msg\":\"" + jsonEscape(msg) + "\"}";
}

static std::string errJson(const std::string& msg)
{
    return "{\"code\":-1,\"msg\":\"" + jsonEscape(msg) + "\"}";
}

// ReservoirList -> vector（你的查找、排序、哈希都是按 vector 写的）
static std::vector<Reservoir> listToVector(const ReservoirList& list)
{
    std::vector<Reservoir> v;
    for (int i = 0; i < list.size(); ++i)
    {
        v.push_back(list.at(i));
    }
    return v;
}

// vector 的结果写回 ReservoirList
static void vectorToList(const std::vector<Reservoir>& v)
{
    g_list.clear();
    for (size_t i = 0; i < v.size(); ++i)
    {
        g_list.add(v[i]);
    }
}

static void rebuildHash()
{
    g_hash.build(listToVector(g_list));
}

// 从 JSON 文本里取一个字段的值（只够本项目用）
static std::string getJsonValue(const std::string& json, const std::string& key)
{
    std::string pat = "\"" + key + "\"";
    size_t p = json.find(pat);
    if (p == std::string::npos) return "";
    p = json.find(':', p + pat.size());
    if (p == std::string::npos) return "";
    ++p;
    while (p < json.size() && (json[p] == ' ' || json[p] == '\t' || json[p] == '\n' || json[p] == '\r')) ++p;
    if (p >= json.size()) return "";

    std::string out;
    if (json[p] == '"')
    {
        ++p;
        while (p < json.size() && json[p] != '"')
        {
            if (json[p] == '\\' && p + 1 < json.size()) ++p;
            out.push_back(json[p]);
            ++p;
        }
    }
    else
    {
        while (p < json.size() && json[p] != ',' && json[p] != '}')
        {
            out.push_back(json[p]);
            ++p;
        }
    }
    return out;
}

static Reservoir parseReservoir(const std::string& body)
{
    Reservoir r;
    r.id = std::atoi(getJsonValue(body, "id").c_str());
    r.name = getJsonValue(body, "name");
    r.basin = getJsonValue(body, "basin");
    r.totalCapacity = std::atof(getJsonValue(body, "capacity").c_str());
    r.floodLimitLevel = std::atof(getJsonValue(body, "floodLimit").c_str());
    r.normalLevel = std::atof(getJsonValue(body, "normalWater").c_str());
    r.deadLevel = std::atof(getJsonValue(body, "deadWater").c_str());
    r.buildYear = std::atoi(getJsonValue(body, "buildYear").c_str());
    return r;
}

static void loadDataAtStartup()
{
    // exe 在 out/build/x64-Debug 下，往上找几层才能找到 data 文件夹
    std::string candidates[4] = {
        "data\\reservoirs.txt",
        "..\\data\\reservoirs.txt",
        "..\\..\\data\\reservoirs.txt",
        "..\\..\\..\\data\\reservoirs.txt"
    };
    for (int i = 0; i < 4; ++i)
    {
        std::ifstream fin(candidates[i].c_str());
        if (fin.good())
        {
            g_dataPath = candidates[i];
            break;
        }
    }
    g_list.clear();
    FileManager::loadFromFile(g_list, g_dataPath);
    rebuildHash();
}

// ==================== 各个接口 ====================

// 按编号查（用哈希表）
static std::string apiSearchById(int id)
{
    rebuildHash();
    int idx = g_hash.find(id);
    std::vector<Reservoir> v;
    if (idx >= 0 && idx < g_list.size())
    {
        v.push_back(g_list.at(idx));
    }
    return "{\"code\":0,\"list\":" + arrayToJson(v) + "}";
}

// 统计：流域数量 + 大中小型数量（总库容单位按亿立方米算）
static std::string apiStat()
{
    std::vector<Reservoir> all = listToVector(g_list);

    std::vector<std::string> basins;
    std::vector<int> counts;
    for (size_t i = 0; i < all.size(); ++i)
    {
        bool found = false;
        for (size_t k = 0; k < basins.size(); ++k)
        {
            if (basins[k] == all[i].basin) { counts[k]++; found = true; break; }
        }
        if (!found)
        {
            basins.push_back(all[i].basin);
            counts.push_back(1);
        }
    }

    int big = 0, middle = 0, small = 0;
    for (size_t i = 0; i < all.size(); ++i)
    {
        if (all[i].totalCapacity >= 1.0) big++;
        else if (all[i].totalCapacity >= 0.1) middle++;
        else small++;
    }

    std::string s = "{\"code\":0,\"basinCount\":[";
    for (size_t i = 0; i < basins.size(); ++i)
    {
        if (i > 0) s += ",";
        s += "{\"basin\":\"" + jsonEscape(basins[i]) + "\",\"count\":" + std::to_string(counts[i]) + "}";
    }
    s += "],\"sizeStat\":{\"big\":" + std::to_string(big);
    s += ",\"middle\":" + std::to_string(middle);
    s += ",\"small\":" + std::to_string(small) + "}";
    s += ",\"total\":" + std::to_string((int)all.size()) + "}";
    return s;
}

// 预警：汛限水位不低于正常蓄水位（参数矛盾），或两者差不到 1 米（调蓄空间不足）
static std::string apiWarning()
{
    std::vector<Reservoir> all = listToVector(g_list);
    std::vector<Reservoir> warn;
    for (size_t i = 0; i < all.size(); ++i)
    {
        double space = all[i].normalLevel - all[i].floodLimitLevel;
        if (space < 1.0)
        {
            warn.push_back(all[i]);
        }
    }
    return "{\"code\":0,\"list\":" + arrayToJson(warn) + "}";
}

// 按流域导出（前端拿到列表后自己拼 txt）
static std::string apiExportBasin(const std::string& basin)
{
    std::vector<Reservoir> all = listToVector(g_list);
    std::vector<Reservoir> v = binarySearchByBasin(all, basin);
    return "{\"code\":0,\"list\":" + arrayToJson(v) + "}";
}

// ==================== 静态网页文件（浏览器直接开 http://127.0.0.1:8080 就能用） ====================

static std::string findWebRoot()
{
    std::string candidates[4] = {
        "web_frontend",
        "..\\web_frontend",
        "..\\..\\web_frontend",
        "..\\..\\..\\web_frontend"
    };
    for (int i = 0; i < 4; ++i)
    {
        std::string test = candidates[i] + "\\index.html";
        std::ifstream fin(test.c_str());
        if (fin.good()) return candidates[i];
    }
    return "web_frontend";
}

static std::string contentTypeOf(const std::string& name)
{
    size_t dot = name.find_last_of('.');
    std::string ext = (dot == std::string::npos) ? "" : name.substr(dot);
    if (ext == ".html") return "text/html; charset=utf-8";
    if (ext == ".css") return "text/css; charset=utf-8";
    if (ext == ".js") return "application/javascript; charset=utf-8";
    if (ext == ".png") return "image/png";
    if (ext == ".jpg" || ext == ".jpeg") return "image/jpeg";
    if (ext == ".ico") return "image/x-icon";
    return "text/plain; charset=utf-8";
}

static bool serveStatic(const std::string& path, std::string& content, std::string& ctype)
{
    std::string name = path;
    if (name == "/") name = "/index.html";
    if (name.find("..") != std::string::npos) return false;

    std::ifstream fin((g_webRoot + name).c_str(), std::ios::binary);
    if (!fin.good()) return false;

    std::ostringstream oss;
    oss << fin.rdbuf();
    content = oss.str();
    ctype = contentTypeOf(name);
    return true;
}

// 路由：返回 JSON 文本
static std::string route(const std::string& method, const std::string& path, const std::string& body)
{
    // 去掉请求行里可能带的查询串
    std::string p = path;
    size_t q = p.find('?');
    if (q != std::string::npos) p = p.substr(0, q);

    // 登录
    if (p == "/api/login" && method == "POST")
    {
        std::string u = getJsonValue(body, "username");
        std::string pw = getJsonValue(body, "password");
        if (u == "admin" && pw == "123456")
            return "{\"code\":0,\"role\":\"admin\",\"msg\":\"管理员登录成功\"}";
        if (u == "viewer" && pw == "123")
            return "{\"code\":0,\"role\":\"viewer\",\"msg\":\"查看者登录成功\"}";
        return "{\"code\":-1,\"msg\":\"账号或密码错误\"}";
    }

    // 全部列表
    if (p == "/api/reservoirs" && method == "GET")
    {
        return "{\"code\":0,\"list\":" + arrayToJson(listToVector(g_list)) + "}";
    }

    // 新增
    if (p == "/api/reservoir" && method == "POST")
    {
        Reservoir r = parseReservoir(body);
        if (r.id <= 0) return errJson("编号必须大于 0");
        if (g_list.findById(r.id) != 0) return errJson("编号已存在");
        if (!g_list.add(r)) return errJson("新增失败");
        rebuildHash();
        return okJson("新增成功");
    }

    // 修改
    if (p == "/api/reservoir" && method == "PUT")
    {
        Reservoir r = parseReservoir(body);
        if (r.id <= 0) return errJson("编号必须大于 0");
        if (!g_list.update(r.id, r)) return errJson("找不到该编号，或新编号重复");
        rebuildHash();
        return okJson("修改成功");
    }

    // 删除：/api/reservoir/<id>
    if (p.compare(0, 15, "/api/reservoir/") == 0 && method == "DELETE")
    {
        int id = std::atoi(p.substr(15).c_str());
        if (!g_list.remove(id)) return errJson("不存在该水库");
        rebuildHash();
        return okJson("删除成功");
    }

    // 哈希按编号查：/api/search/id/<id>
    if (p.compare(0, 15, "/api/search/id/") == 0 && method == "GET")
    {
        int id = std::atoi(p.substr(15).c_str());
        return apiSearchById(id);
    }

    // 折半查找：名称 / 流域
    if (p == "/api/search" && method == "POST")
    {
        std::string type = getJsonValue(body, "type");
        std::string key = getJsonValue(body, "key");
        std::vector<Reservoir> all = listToVector(g_list);
        std::vector<Reservoir> res;
        if (type == "name") res = binarySearchByName(all, key);
        else if (type == "basin") res = binarySearchByBasin(all, key);
        return "{\"code\":0,\"list\":" + arrayToJson(res) + "}";
    }

    // 排序
    if (p == "/api/sort" && method == "POST")
    {
        std::string mode = getJsonValue(body, "mode");
        std::vector<Reservoir> v = listToVector(g_list);
        if (mode == "capacity_desc")
        {
            quickSortByCapacity(v);
            vectorToList(v);
            rebuildHash();
            return okJson("已按总库容降序排序");
        }
        if (mode == "year_asc")
        {
            mergeSortByYear(v);
            vectorToList(v);
            rebuildHash();
            return okJson("已按建成年份升序排序");
        }
        return errJson("未知的排序方式");
    }

    // 文件加载
    if (p == "/api/file/load" && method == "GET")
    {
        g_list.clear();
        if (!FileManager::loadFromFile(g_list, g_dataPath)) return errJson("文件不存在：" + g_dataPath);
        rebuildHash();
        return okJson("加载完成，共 " + std::to_string(g_list.size()) + " 条");
    }

    // 文件保存
    if (p == "/api/file/save" && method == "GET")
    {
        if (!FileManager::saveToFile(g_list, g_dataPath))
        {
            CreateDirectoryA("data", 0);
            if (!FileManager::saveToFile(g_list, "data\\reservoirs.txt"))
                return errJson("保存失败：无法写入 " + g_dataPath);
            g_dataPath = "data\\reservoirs.txt";
        }
        return okJson("保存完成：" + g_dataPath);
    }

    // 流域报表
    if (p == "/api/export/basin" && method == "POST")
    {
        return apiExportBasin(getJsonValue(body, "basin"));
    }

    // 统计
    if (p == "/api/stat" && method == "GET")
    {
        return apiStat();
    }

    // 预警
    if (p == "/api/warning" && method == "GET")
    {
        return apiWarning();
    }

    return errJson("接口不存在：" + method + " " + p);
}

// ==================== HTTP 收发 ====================

static void sendAll(SOCKET s, const std::string& data)
{
    int sent = 0;
    int total = (int)data.size();
    while (sent < total)
    {
        int n = send(s, data.c_str() + sent, total - sent, 0);
        if (n <= 0) break;
        sent += n;
    }
}

static void handleClient(SOCKET client)
{
    std::string buf;
    char tmp[4096];
    size_t headerEnd = std::string::npos;

    // 先收到完整的请求头
    while (true)
    {
        headerEnd = buf.find("\r\n\r\n");
        if (headerEnd != std::string::npos) break;
        int n = recv(client, tmp, sizeof(tmp), 0);
        if (n <= 0) return;
        buf.append(tmp, n);
        if (buf.size() > 1024 * 1024) return;
    }

    std::string header = buf.substr(0, headerEnd);
    std::string body = buf.substr(headerEnd + 4);

    // 取 Content-Length，把 body 收完
    size_t contentLen = 0;
    size_t clPos = header.find("Content-Length:");
    if (clPos == std::string::npos) clPos = header.find("content-length:");
    if (clPos != std::string::npos)
    {
        contentLen = (size_t)std::atoi(header.substr(clPos + 15).c_str());
    }
    while (body.size() < contentLen)
    {
        int n = recv(client, tmp, sizeof(tmp), 0);
        if (n <= 0) break;
        body.append(tmp, n);
    }
    if (body.size() > contentLen) body = body.substr(0, contentLen);

    // 解析请求行
    size_t sp1 = header.find(' ');
    size_t sp2 = (sp1 == std::string::npos) ? std::string::npos : header.find(' ', sp1 + 1);
    std::string method = "GET";
    std::string path = "/";
    if (sp1 != std::string::npos && sp2 != std::string::npos)
    {
        method = header.substr(0, sp1);
        path = header.substr(sp1 + 1, sp2 - sp1 - 1);
    }

    std::string respBody;
    std::string respType = "application/json; charset=utf-8";
    std::string statusLine = "HTTP/1.1 200 OK\r\n";

    if (method == "OPTIONS")
    {
        respBody = "";
        statusLine = "HTTP/1.1 204 No Content\r\n";
    }
    else
    {
        std::string content;
        std::string ctype;
        if (method == "GET" && path.compare(0, 5, "/api/") != 0 && serveStatic(path, content, ctype))
        {
            respBody = content;
            respType = ctype;
        }
        else
        {
            respBody = route(method, path, body);
        }
    }

    std::string resp = statusLine;
    resp += "Access-Control-Allow-Origin: *\r\n";
    resp += "Access-Control-Allow-Methods: GET,POST,PUT,DELETE,OPTIONS\r\n";
    resp += "Access-Control-Allow-Headers: Content-Type\r\n";
    resp += "Content-Type: " + respType + "\r\n";
    resp += "Content-Length: " + std::to_string((int)respBody.size()) + "\r\n";
    resp += "Connection: close\r\n\r\n";
    resp += respBody;

    sendAll(client, resp);
    std::cout << method << " " << path << "  返回 " << respBody.size() << " 字节\n";
}

int main()
{
    SetConsoleOutputCP(65001);

    loadDataAtStartup();
    g_webRoot = findWebRoot();
    std::cout << "数据文件：" << g_dataPath << "，共 " << g_list.size() << " 条水库记录\n";
    std::cout << "网页目录：" << g_webRoot << "\n";

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        std::cout << "WSAStartup 失败\n";
        return 1;
    }

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);
    if (server == INVALID_SOCKET)
    {
        std::cout << "创建 socket 失败\n";
        WSACleanup();
        return 1;
    }

    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);          // 监听所有网卡，局域网可访问


    if (bind(server, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        std::cout << "绑定 8080 端口失败（端口可能被占用，先关掉上一个 web_server）\n";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    if (listen(server, 16) == SOCKET_ERROR)
    {
        std::cout << "listen 失败\n";
        closesocket(server);
        WSACleanup();
        return 1;
    }

    std::cout << "服务已启动：http://127.0.0.1:8080\n";
    std::cout << "浏览器打开 web_frontend/index.html 使用，本窗口不要关闭\n";

    while (true)
    {
        SOCKET client = accept(server, 0, 0);
        if (client == INVALID_SOCKET) continue;
        handleClient(client);
        closesocket(client);
    }

    closesocket(server);
    WSACleanup();
    return 0;
}

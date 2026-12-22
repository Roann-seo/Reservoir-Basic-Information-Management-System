#include <iostream>
#include <string>
#include "crow.h"
#include "Reservoir.h"
#include "ReservoirList.h"
#include "HashTable.h"
#include "Search.h"
#include "Sort.h"
#include "FileManager.h"

ReservoirList g_list;
HashTable g_hash;
FileManager g_file;

//简单权限：管理员 admin / 普通 viewer
crow::json::wvalue g_user;

int main()
{
    crow::SimpleApp app;

    //跨域
    CROW_CATCHALL_ROUTE()
    ([](const crow::request &req) {
        crow::response res;
        res.set_header("Access-Control-Allow-Origin", "*");
        res.set_header("Access-Control-Allow-Methods", "GET,POST,PUT,DELETE,OPTIONS");
        res.set_header("Access-Control-Allow-Headers", "Content-Type");
        if (req.method == crow::HTTPMethod::Options)
        {
            res.code = 204;
            return res;
        }
        return crow::response(crow::status::NOT_FOUND);
    });

    // 登录接口
    CROW_ROUTE(app, "/api/login").methods(crow::HTTPMethod::Post)
    ([](const crow::request &req) {
        auto j = crow::json::load(req.body);
        std::string u = j["username"].s();
        std::string p = j["password"].s();
        crow::json::wvalue ret;
        if (u == "admin" && p == "123456")
        {
            ret["code"] = 0;
            ret["role"] = "admin";
            ret["msg"] = "管理员登录成功";
        }
        else if (u == "viewer" && p == "123")
        {
            ret["code"] = 0;
            ret["role"] = "viewer";
            ret["msg"] = "查看者登录成功";
        }
        else
        {
            ret["code"] = -1;
            ret["msg"] = "账号密码错误";
        }
        return crow::response(ret);
    });

    //获取全部
    CROW_ROUTE(app, "/api/reservoirs").methods(crow::HTTPMethod::Get)
    ([]() {
        auto all = g_list.getAll();
        crow::json::wvalue res;
        crow::json::wvalue::array arr;
        for (auto &r : all)
        {
            crow::json::wvalue o;
            o["id"] = r.id;
            o["name"] = r.name;
            o["basin"] = r.basin;
            o["capacity"] = r.capacity;
            o["floodLimit"] = r.floodLimit;
            o["normalWater"] = r.normalWater;
            o["deadWater"] = r.deadWater;
            o["buildYear"] = r.buildYear;
            arr.emplace_back(std::move(o));
        }
        res["list"] = std::move(arr);
        res["code"] = 0;
        return crow::response(res);
    });

    //新增
    CROW_ROUTE(app, "/api/reservoir").methods(crow::HTTPMethod::Post)
    ([](const crow::request &req) {
        auto j = crow::json::load(req.body);
        Reservoir r;
        r.id = j["id"].i();
        r.name = j["name"].s();
        r.basin = j["basin"].s();
        r.capacity = j["capacity"].d();
        r.floodLimit = j["floodLimit"].d();
        r.normalWater = j["normalWater"].d();
        r.deadWater = j["deadWater"].d();
        r.buildYear = j["buildYear"].i();
        bool ok = g_list.add(r);
        crow::json::wvalue ret;
        ret["code"] = ok ? 0 : -1;
        ret["msg"] = ok ? "新增成功" : "编号重复";
        return crow::response(ret);
    });

    //修改
    CROW_ROUTE(app, "/api/reservoir").methods(crow::HTTPMethod::Put)
    ([](const crow::request &req) {
        auto j = crow::json::load(req.body);
        Reservoir r;
        r.id = j["id"].i();
        r.name = j["name"].s();
        r.basin = j["basin"].s();
        r.capacity = j["capacity"].d();
        r.floodLimit = j["floodLimit"].d();
        r.normalWater = j["normalWater"].d();
        r.deadWater = j["deadWater"].d();
        r.buildYear = j["buildYear"].i();
        bool ok = g_list.update(r);
        crow::json::wvalue ret;
        ret["code"] = ok ? 0 : -1;
        ret["msg"] = ok ? "修改成功" : "找不到该编号";
        return crow::response(ret);
    });

    //删除
    CROW_ROUTE(app, "/api/reservoir/<int>").methods(crow::HTTPMethod::Delete)
    ([](int id) {
        bool ok = g_list.removeById(id);
        crow::json::wvalue ret;
        ret["code"] = ok ? 0 : -1;
        ret["msg"] = ok ? "删除成功" : "不存在";
        return crow::response(ret);
    });

    //哈希查找：按编号
    CROW_ROUTE(app, "/api/search/id/<int>").methods(crow::HTTPMethod::Get)
    ([](int id) {
        auto r = g_hash.hashFindById(id);
        crow::json::wvalue ret;
        crow::json::wvalue::array arr;
        if (r.has_value())
        {
            crow::json::wvalue o;
            o["id"] = r->id;
            o["name"] = r->name;
            o["basin"] = r->basin;
            o["capacity"] = r->capacity;
            o["floodLimit"] = r->floodLimit;
            o["normalWater"] = r->normalWater;
            o["deadWater"] = r->deadWater;
            o["buildYear"] = r->buildYear;
            arr.emplace_back(std::move(o));
        }
        ret["list"] = std::move(arr);
        ret["code"] = 0;
        return crow::response(ret);
    });

    //折半查找：名称 / 流域，前端传type区分
    CROW_ROUTE(app, "/api/search").methods(crow::HTTPMethod::Post)
    ([](const crow::request &req) {
        auto j = crow::json::load(req.body);
        std::string type = j["type"].s();
        std::string key = j["key"].s();
        std::vector<Reservoir> res;
        if (type == "name")
            res = Search::binarySearchByName(key);
        else if (type == "basin")
            res = Search::binarySearchByBasin(key);
        crow::json::wvalue ret;
        crow::json::wvalue::array arr;
        for (auto &r : res)
        {
            crow::json::wvalue o;
            o["id"] = r.id;
            o["name"] = r.name;
            o["basin"] = r.basin;
            o["capacity"] = r.capacity;
            o["floodLimit"] = r.floodLimit;
            o["normalWater"] = r.normalWater;
            o["deadWater"] = r.deadWater;
            o["buildYear"] = r.buildYear;
            arr.emplace_back(std::move(o));
        }
        ret["list"] = std::move(arr);
        ret["code"] = 0;
        return crow::response(ret);
    });

    //排序：capacity_desc 库容降序 / year_asc 年份升序
    CROW_ROUTE(app, "/api/sort").methods(crow::HTTPMethod::Post)
    ([](const crow::request &req) {
        auto j = crow::json::load(req.body);
        std::string mode = j["mode"].s();
        if (mode == "capacity_desc")
            Sort::sortByCapacityDesc(g_list);
        else if (mode == "year_asc")
            Sort::sortByYearAsc(g_list);
        crow::json::wvalue ret;
        ret["code"] = 0;
        return crow::response(ret);
    });

    //文件加载、保存
    CROW_ROUTE(app, "/api/file/load").methods(crow::HTTPMethod::Get)
    ([]() {
        g_file.load(g_list);
        crow::json::wvalue ret; ret["code"] = 0; ret["msg"] = "加载完成";
        return crow::response(ret);
    });
    CROW_ROUTE(app, "/api/file/save").methods(crow::HTTPMethod::Get)
    ([]() {
        g_file.save(g_list);
        crow::json::wvalue ret; ret["code"] = 0; ret["msg"] = "保存完成";
        return crow::response(ret);
    });

    //导出流域报表
    CROW_ROUTE(app, "/api/export/basin").methods(crow::HTTPMethod::Post)
    ([](const crow::request &req) {
        auto j = crow::json::load(req.body);
        std::string basin = j["basin"].s();
        //后端可以直接生成txt；也可以返回列表由前端下载
        crow::json::wvalue ret;
        auto list = Search::binarySearchByBasin(basin);
        crow::json::wvalue::array arr;
        for (auto &r : list)
        {
            crow::json::wvalue o;
            o["id"] = r.id; o["name"] = r.name; o["basin"] = r.basin;
            o["capacity"] = r.capacity; o["floodLimit"] = r.floodLimit;
            o["normalWater"] = r.normalWater; o["deadWater"] = r.deadWater;
            o["buildYear"] = r.buildYear;
            arr.emplace_back(std::move(o));
        }
        ret["list"] = std::move(arr);
        ret["code"] = 0;
        return crow::response(ret);
    });

    //统计
    CROW_ROUTE(app, "/api/stat").methods(crow::HTTPMethod::Get)
    ([]() {
        crow::json::wvalue ret;
        //这里你自己实现两个统计函数填入
        ret["basinCount"] = ...;
        ret["sizeStat"] = ...;
        ret["code"] = 0;
        return crow::response(ret);
    });

    //水位预警
    CROW_ROUTE(app, "/api/warning").methods(crow::HTTPMethod::Get)
    ([]() {
        auto warnList = Search::getWarningReservoir();
        crow::json::wvalue ret;
        crow::json::wvalue::array arr;
        for (auto &r : warnList)
        {
            crow::json::wvalue o;
            o["id"] = r.id; o["name"] = r.name; o["basin"] = r.basin;
            o["floodLimit"] = r.floodLimit;
            arr.emplace_back(std::move(o));
        }
        ret["list"] = std::move(arr);
        ret["code"] = 0;
        return crow::response(ret);
    });

    std::cout << "服务启动：http://127.0.0.1:8080\n";
    app.port(8080).multithreaded().run();
    return 0;
}

#pragma once
#include <string>
#include <vector>
#include <iostream>

class Resource;

/*
 * Library.h —— 图书馆类（组合 + vector + 文件存取）
 *
 * 实验五：用 vector<Resource*> 管理资源；
 * 实验六：saveAll / loadAll 把资源保存到 data\resources.txt。
 */
class Library
{
public:
    explicit Library(const std::string& name = "星辰图书馆",
                     const std::string& dataDir = "data");
    ~Library();

    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    const std::string& getName() const { return name; }
    int getCount() const { return static_cast<int>(items.size()); }

    bool addResource(Resource* resource);
    Resource* findResource(const std::string& id) const;
    bool removeResource(const std::string& id, std::string& message);
    void showAll() const;

    bool borrowResource(const std::string& id, const std::string& borrower, std::string& message);
    bool returnResource(const std::string& id, std::string& message);

    // 实验六：整表写入 / 读入
    bool saveAll() const;
    bool loadAll();

    void seedDemoData();   // 第一次运行时写入示例资源

private:
    std::string fileName(const std::string& base) const;
    std::vector<Resource*> items;
    std::string name;
    std::string dataDir;
};

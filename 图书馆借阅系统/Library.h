#pragma once
#include <string>
#include <vector>
#include <iostream>

class Resource;

/*
 * Library.h —— 图书馆类（组合关系：图书馆包含一批资源）
 *
 * 实验五：把原来固定大小的对象指针数组换成 vector<Resource*>。
 * 好处是容量自动增长，增加、删除元素都比手写数组移位方便，
 * 也不会再出现“超过 50 本存不下”的问题。
 */
class Library
{
public:
    explicit Library(const std::string& name = "星辰图书馆");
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

private:
    std::vector<Resource*> items;   // 全部资源（基类指针，体现多态）
    std::string name;
};

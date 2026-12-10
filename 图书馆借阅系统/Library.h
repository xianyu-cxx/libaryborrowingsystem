#pragma once
#include <string>
#include <iostream>

class Resource;

/*
 * Library.h —— 图书馆类（组合关系：图书馆包含一批资源）
 *
 * 实验四阶段还用“固定大小的对象指针数组”来存资源，
 * 数组容量是 MAX_COUNT；等实验五再换成 vector。
 */
class Library
{
public:
    explicit Library(const std::string& name = "星辰图书馆");
    ~Library();

    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    const std::string& getName() const { return name; }
    int getCount() const { return count; }

    bool addResource(Resource* resource);
    Resource* findResource(const std::string& id) const;
    bool removeResource(const std::string& id, std::string& message);
    void showAll() const;

    bool borrowResource(const std::string& id, const std::string& borrower, std::string& message);
    bool returnResource(const std::string& id, std::string& message);

private:
    static const int MAX_COUNT = 50;
    Resource* items[MAX_COUNT];
    int count;
    std::string name;
};

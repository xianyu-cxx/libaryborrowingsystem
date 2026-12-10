#include "Library.h"
#include "Resource.h"
#include "Book.h"
#include "Magazine.h"
#include "EResource.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iostream>

Library::Library(const std::string& name, const std::string& dataDir)
    : name(name), dataDir(dataDir)
{
}

Library::~Library()
{
    for (Resource* resource : items)
        delete resource;
    items.clear();
}

std::string Library::fileName(const std::string& base) const
{
    return dataDir + "/" + base;
}

bool Library::addResource(Resource* resource)
{
    if (resource == nullptr)
        return false;
    if (findResource(resource->getId()) != nullptr)
        return false;

    items.push_back(resource);
    return true;
}

Resource* Library::findResource(const std::string& id) const
{
    for (Resource* resource : items)
    {
        if (resource->getId() == id)
            return resource;
    }
    return nullptr;
}

bool Library::removeResource(const std::string& id, std::string& message)
{
    Resource* target = findResource(id);
    if (target == nullptr)
    {
        message = "没有找到编号为 " + id + " 的资源。";
        return false;
    }

    items.erase(std::remove(items.begin(), items.end(), target), items.end());
    delete target;

    message = "已删除资源，编号 " + id + "。";
    return true;
}

void Library::showAll() const
{
    std::cout << "\n当前馆藏资源共 " << items.size() << " 种：\n\n";
    if (items.empty())
    {
        std::cout << "  （暂无资源，请先添加）\n";
        return;
    }

    int index = 1;
    for (const Resource* resource : items)
    {
        std::cout << "  <" << index++ << "> ";
        std::cout << *resource;
        std::cout << "\n";
    }
}

bool Library::borrowResource(const std::string& id, const std::string& borrower,
                             std::string& message)
{
    Resource* resource = findResource(id);
    if (resource == nullptr)
    {
        message = "资源不存在，请检查编号。";
        return false;
    }
    if (!resource->isAvailable())
    {
        message = "《" + resource->getName() + "》已经全部借出。";
        return false;
    }

    resource->borrowOne();
    message = borrower + " 借阅成功！《" + resource->getName() + "》借期 "
              + std::to_string(resource->getBorrowDays()) + " 天，可借数量剩 "
              + std::to_string(resource->getAvailNum()) + "。";
    return true;
}

bool Library::returnResource(const std::string& id, std::string& message)
{
    Resource* resource = findResource(id);
    if (resource == nullptr)
    {
        message = "资源不存在，请检查编号。";
        return false;
    }
    if (!resource->giveBackOne())
    {
        message = "该资源没有借出记录，无法归还。";
        return false;
    }

    message = "归还成功！《" + resource->getName() + "》现在可借 "
              + std::to_string(resource->getAvailNum()) + " 份。";
    return true;
}

// ================= 实验六：文件存取 =================

bool Library::saveAll() const
{
    std::error_code error;
    std::filesystem::create_directories(dataDir, error);   // 目录不存在就建

    std::ofstream out(fileName("resources.txt"));
    if (!out)
        return false;

    for (const Resource* resource : items)
        out << resource->serialize() << "\n";   // 每个对象一行，由子类决定内容

    return true;
}

bool Library::loadAll()
{
    std::ifstream in(fileName("resources.txt"));
    if (!in)
        return false;      // 文件不存在，交给调用者写示例数据

    for (Resource* resource : items)
        delete resource;
    items.clear();

    std::string line;
    while (std::getline(in, line))
    {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;

        Resource* resource = Resource::createFromLine(line);
        if (resource == nullptr)
            continue;

        if (findResource(resource->getId()) != nullptr)
            delete resource;          // 编号重复，丢弃
        else
            items.push_back(resource);
    }

    return true;
}

void Library::seedDemoData()
{
    addResource(new Book("B001", "C++程序设计（第4版）", "9787302590625", 5,
                         "郑莉", "清华大学出版社", 59.80, 420));
    addResource(new Book("B002", "算法导论（原书第3版）", "9787111407010", 3,
                         "Thomas H. Cormen", "机械工业出版社", 128.00, 780));
    addResource(new Magazine("M001", "读者（2026年第20期）", "CN62-1118/Z", 3,
                             "2026-10", "甘肃人民出版社"));
    addResource(new EResource("E001", "C++ Primer 中文版（电子版）",
                              "https://library.example.com/ebook/cpp-primer", 10,
                              "2028-12", "PDF"));
}

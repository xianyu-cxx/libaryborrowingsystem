#include "Library.h"
#include "Resource.h"

#include <algorithm>
#include <iostream>

Library::Library(const std::string& name)
    : name(name)
{
}

Library::~Library()
{
    // delete 的是基类指针，靠虚析构才能把子类对象完整释放
    for (Resource* resource : items)
        delete resource;
    items.clear();
}

bool Library::addResource(Resource* resource)
{
    if (resource == nullptr)
        return false;
    if (findResource(resource->getId()) != nullptr)
        return false;

    items.push_back(resource);   // 放到 vector 末尾，容量自动增长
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

    // remove 把要删的元素挪到末尾并返回新末尾，erase 再真正删除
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
        // *resource 是基类引用，operator<< 内部调用虚函数 showInfo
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

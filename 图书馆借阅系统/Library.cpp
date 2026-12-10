#include "Library.h"
#include "Resource.h"

#include <iostream>

Library::Library(const std::string& name)
    : count(0), name(name)
{
    for (int i = 0; i < MAX_COUNT; ++i)
        items[i] = nullptr;
}

Library::~Library()
{
    // delete 的是基类指针，靠虚析构才能把子类对象完整释放
    for (int i = 0; i < count; ++i)
    {
        delete items[i];
        items[i] = nullptr;
    }
}

bool Library::addResource(Resource* resource)
{
    if (resource == nullptr)
        return false;
    if (count >= MAX_COUNT)
        return false;
    if (findResource(resource->getId()) != nullptr)
        return false;

    items[count++] = resource;
    return true;
}

Resource* Library::findResource(const std::string& id) const
{
    for (int i = 0; i < count; ++i)
    {
        if (items[i]->getId() == id)
            return items[i];
    }
    return nullptr;
}

bool Library::removeResource(const std::string& id, std::string& message)
{
    for (int i = 0; i < count; ++i)
    {
        if (items[i]->getId() != id)
            continue;

        // 后面的元素整体前移一位
        delete items[i];
        for (int j = i; j < count - 1; ++j)
            items[j] = items[j + 1];
        items[count - 1] = nullptr;
        --count;

        message = "已删除资源，编号 " + id + "。";
        return true;
    }

    message = "没有找到编号为 " + id + " 的资源。";
    return false;
}

void Library::showAll() const
{
    std::cout << "\n当前馆藏资源共 " << count << " 种：\n\n";
    if (count == 0)
    {
        std::cout << "  （暂无资源，请先添加）\n";
        return;
    }

    for (int i = 0; i < count; ++i)
    {
        std::cout << "  <" << (i + 1) << "> ";
        // *items[i] 是基类引用，operator<< 内部调用虚函数 showInfo
        std::cout << *items[i];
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

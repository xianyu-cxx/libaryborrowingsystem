#include "Resource.h"

Resource::Resource()
    : id(""), name(""), code(""), totalNum(0), availNum(0)
{
}

Resource::Resource(const std::string& id, const std::string& name,
                   const std::string& code, int totalNum)
    : id(id), name(name), code(code),
      totalNum(totalNum > 0 ? totalNum : 0),
      availNum(totalNum > 0 ? totalNum : 0)
{
}

Resource::~Resource()
{
}

void Resource::addCount(int num)
{
    if (num <= 0)
        return;
    totalNum += num;
    availNum += num;
}

bool Resource::reduceCount(int num)
{
    if (num <= 0)
        return false;
    if (availNum < num)
        return false;
    totalNum -= num;
    availNum -= num;
    return true;
}

bool Resource::setTotalNum(int num)
{
    const int borrowedCount = totalNum - availNum;
    if (num < 1 || num < borrowedCount)
        return false;
    totalNum = num;
    availNum = num - borrowedCount;
    return true;
}

bool Resource::borrowOne()
{
    if (availNum <= 0)
        return false;
    --availNum;
    return true;
}

bool Resource::giveBackOne()
{
    if (availNum >= totalNum)
        return false;
    ++availNum;
    return true;
}

std::ostream& operator<<(std::ostream& os, const Resource& resource)
{
    // 基类引用调用虚函数，实际执行的是子类版本
    resource.showInfo(os);
    return os;
}

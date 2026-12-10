#include "Resource.h"
#include "Book.h"
#include "Magazine.h"
#include "EResource.h"

#include <sstream>
#include <vector>
#include <cstdlib>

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
    if (num <= 0 || availNum < num)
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

// 把一行文本按 '|' 切开
static std::vector<std::string> splitLine(const std::string& line)
{
    std::vector<std::string> parts;
    std::string current;
    for (char ch : line)
    {
        if (ch == Resource::SEP)
        {
            parts.push_back(current);
            current.clear();
        }
        else
        {
            current.push_back(ch);
        }
    }
    parts.push_back(current);
    return parts;
}

// 工厂函数：根据第一列的类型创建对应子类
Resource* Resource::createFromLine(const std::string& line)
{
    const std::vector<std::string> f = splitLine(line);
    if (f.size() < 6)
        return nullptr;

    const std::string type = f[0];
    const int total = std::atoi(f[4].c_str());
    const int avail = std::atoi(f[5].c_str());
    if (total <= 0)
        return nullptr;

    if (type == "图书" && f.size() >= 10)
    {
        return new Book(f[1], f[2], f[3], total, avail, f[6], f[7],
                        std::atof(f[8].c_str()), std::atoi(f[9].c_str()));
    }
    if (type == "杂志" && f.size() >= 8)
        return new Magazine(f[1], f[2], f[3], total, avail, f[6], f[7]);
    if (type == "电子资源" && f.size() >= 8)
        return new EResource(f[1], f[2], f[3], total, avail, f[6], f[7]);

    return nullptr;
}

std::ostream& operator<<(std::ostream& os, const Resource& resource)
{
    resource.showInfo(os);
    return os;
}

#include "Resource.h"
#include "TextUtil.h"
#include "Book.h"
#include "Magazine.h"
#include "EResource.h"

#include <vector>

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
    // 基类本身没有需要释放的资源；这里的空实现是为了给子类一个统一的虚析构入口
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
    // 只能减少“还放在库里”的那部分，已经借出去的书得先还回来才能减少
    if (availNum < num)
        return false;
    totalNum -= num;
    availNum -= num;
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

/*
 * 工厂函数：根据一行文本创建对应的子类对象。
 * 文本格式：类型|编号|名称|标识|总量|可借|子类自己的字段...
 * 文件里的第一行不是这里处理，这里只负责一“条”记录。
 */
Resource* Resource::createFromLine(const std::string& line)
{
    const std::vector<std::string> fields = splitLine(line);
    if (fields.size() < 6)
        return nullptr;

    const std::string type = trim(fields[0]);
    const std::string id = trim(fields[1]);
    const std::string name = trim(fields[2]);
    const std::string code = trim(fields[3]);
    const int total = toInt(fields[4], 0);
    const int avail = toInt(fields[5], 0);
    if (id.empty() || total <= 0)
        return nullptr;

    if (type == "图书" && fields.size() >= 10)
    {
        return new Book(id, name, code, total, avail,
                        trim(fields[6]), trim(fields[7]),
                        toDouble(fields[8], 0.0), toInt(fields[9], 0));
    }
    if (type == "杂志" && fields.size() >= 8)
    {
        return new Magazine(id, name, code, total, avail,
                            trim(fields[6]), trim(fields[7]));
    }
    if (type == "电子资源" && fields.size() >= 8)
    {
        return new EResource(id, name, code, total, avail,
                             trim(fields[6]), trim(fields[7]));
    }
    return nullptr;
}

std::ostream& operator<<(std::ostream& os, const Resource& resource)
{
    // 这里通过基类引用调用虚函数 showInfo，实际执行的是子类的版本 —— 这就是多态
    resource.showInfo(os);
    return os;
}

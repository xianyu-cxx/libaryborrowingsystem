#include "Reader.h"
#include "TextUtil.h"
#include "Student.h"
#include "Teacher.h"

#include <vector>

Reader::Reader()
    : id(""), name(""), dept(""), password(""), maxBorrow(5), borrowed(0)
{
}

Reader::Reader(const std::string& id, const std::string& name, const std::string& dept,
               const std::string& password, int maxBorrow)
    : id(id), name(name), dept(dept), password(password),
      maxBorrow(maxBorrow > 0 ? maxBorrow : 1), borrowed(0)
{
}

Reader::Reader(const std::string& id, const std::string& name, const std::string& dept,
               const std::string& password, int maxBorrow, int borrowed)
    : id(id), name(name), dept(dept), password(password),
      maxBorrow(maxBorrow > 0 ? maxBorrow : 1),
      borrowed(borrowed >= 0 ? borrowed : 0)
{
    if (this->borrowed > this->maxBorrow)
        this->borrowed = this->maxBorrow;
}

Reader::~Reader()
{
}

void Reader::setMaxBorrow(int value)
{
    maxBorrow = (value > 0) ? value : 1;
    if (borrowed > maxBorrow)
        borrowed = maxBorrow;
}

bool Reader::borrowOne()
{
    if (!canBorrow())
        return false;
    ++borrowed;
    return true;
}

bool Reader::giveBackOne()
{
    if (borrowed <= 0)
        return false;
    --borrowed;
    return true;
}

void Reader::showInfo(std::ostream& os) const
{
    os << "  [" << getType() << "] " << name << "（" << id << "）  院系：" << dept << "\n"
       << "      最多可借 " << maxBorrow << " 本，当前已借 " << borrowed << " 本；"
       << "借期 " << getBorrowDays() << " 天，逾期每天罚款 " << money(getFinePerDay()) << " 元\n";
}

// 工厂函数：根据一行文本创建学生或教师对象
Reader* Reader::createFromLine(const std::string& line)
{
    const std::vector<std::string> fields = splitLine(line);
    if (fields.size() < 7)
        return nullptr;

    const std::string type = trim(fields[0]);
    const std::string id = trim(fields[1]);
    const std::string name = trim(fields[2]);
    const std::string dept = trim(fields[3]);
    const std::string password = trim(fields[4]);
    const int maxBorrow = toInt(fields[5], 5);
    const int borrowed = toInt(fields[6], 0);
    if (id.empty() || name.empty())
        return nullptr;

    if (type == "学生" && fields.size() >= 8)
        return new Student(id, name, dept, password, maxBorrow, borrowed, trim(fields[7]));

    if (type == "教师" && fields.size() >= 8)
        return new Teacher(id, name, dept, password, maxBorrow, borrowed, trim(fields[7]));

    return nullptr;
}

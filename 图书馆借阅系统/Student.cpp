#include "Student.h"

#include <sstream>

Student::Student()
    : Reader(), major("")
{
}

Student::Student(const std::string& id, const std::string& name, const std::string& dept,
                 const std::string& password, int maxBorrow, const std::string& major)
    : Reader(id, name, dept, password, maxBorrow), major(major)
{
}

Student::Student(const std::string& id, const std::string& name, const std::string& dept,
                 const std::string& password, int maxBorrow, int borrowed,
                 const std::string& major)
    : Reader(id, name, dept, password, maxBorrow, borrowed), major(major)
{
}

Student::~Student()
{
}

std::string Student::getType() const
{
    return "学生";
}

int Student::getBorrowDays() const
{
    return 30;
}

double Student::getFinePerDay() const
{
    return 0.20;
}

void Student::showInfo(std::ostream& os) const
{
    // 先调用基类的 showInfo 输出公共部分，再补充学生独有的“专业”
    Reader::showInfo(os);
    os << "      专业：" << major << "\n";
}

std::string Student::serialize() const
{
    std::ostringstream oss;
    oss << getType() << SEP << id << SEP << name << SEP << dept << SEP
        << password << SEP << maxBorrow << SEP << borrowed << SEP << major;
    return oss.str();
}

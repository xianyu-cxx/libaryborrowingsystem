#include "Teacher.h"

#include <sstream>

Teacher::Teacher()
    : Reader(), title("")
{
}

Teacher::Teacher(const std::string& id, const std::string& name, const std::string& dept,
                 const std::string& password, int maxBorrow, const std::string& title)
    : Reader(id, name, dept, password, maxBorrow), title(title)
{
}

Teacher::Teacher(const std::string& id, const std::string& name, const std::string& dept,
                 const std::string& password, int maxBorrow, int borrowed,
                 const std::string& title)
    : Reader(id, name, dept, password, maxBorrow, borrowed), title(title)
{
}

Teacher::~Teacher()
{
}

std::string Teacher::getType() const
{
    return "ΩÃ ¶";
}

int Teacher::getBorrowDays() const
{
    return 60;
}

double Teacher::getFinePerDay() const
{
    return 0.10;
}

void Teacher::showInfo(std::ostream& os) const
{
    Reader::showInfo(os);
    os << "      ÷∞≥∆£∫" << title << "\n";
}

std::string Teacher::serialize() const
{
    std::ostringstream oss;
    oss << getType() << SEP << id << SEP << name << SEP << dept << SEP
        << password << SEP << maxBorrow << SEP << borrowed << SEP << title;
    return oss.str();
}

#include "Magazine.h"
#include "TextUtil.h"

#include <sstream>

Magazine::Magazine()
    : Resource(), issue(""), press("")
{
}

Magazine::Magazine(const std::string& id, const std::string& name, const std::string& issn,
                   int totalNum, const std::string& issue, const std::string& press)
    : Resource(id, name, issn, totalNum), issue(issue), press(press)
{
}

Magazine::Magazine(const std::string& id, const std::string& name, const std::string& issn,
                   int totalNum, int availNum, const std::string& issue, const std::string& press)
    : Resource(id, name, issn, totalNum), issue(issue), press(press)
{
    availNum = (availNum < 0) ? 0 : (availNum > totalNum ? totalNum : availNum);
}

Magazine::~Magazine()
{
}

std::string Magazine::getType() const
{
    return "杂志";
}

int Magazine::getBorrowDays() const
{
    return 15;
}

void Magazine::showInfo(std::ostream& os) const
{
    os << "  [杂志] 《" << name << "》  编号：" << id << "\n"
       << "      ISSN：" << code << "    期号：" << issue << "    出版：" << press << "\n"
       << "      馆藏 " << totalNum << " 本，可借 " << availNum << " 本，借期 " << getBorrowDays() << " 天\n";
}

std::string Magazine::serialize() const
{
    std::ostringstream oss;
    oss << getType() << SEP << id << SEP << name << SEP << code << SEP
        << totalNum << SEP << availNum << SEP << issue << SEP << press;
    return oss.str();
}

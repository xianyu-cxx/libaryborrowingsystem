#include "Book.h"
#include "TextUtil.h"

#include <sstream>

Book::Book()
    : Resource(), author(""), press(""), price(0.0), pages(0)
{
}

Book::Book(const std::string& id, const std::string& name, const std::string& isbn,
           int totalNum, const std::string& author, const std::string& press,
           double price, int pages)
    : Resource(id, name, isbn, totalNum),
      author(author), press(press), price(price), pages(pages)
{
}

Book::Book(const std::string& id, const std::string& name, const std::string& isbn,
           int totalNum, int availNum, const std::string& author, const std::string& press,
           double price, int pages)
    : Resource(id, name, isbn, totalNum),
      author(author), press(press), price(price), pages(pages)
{
    // 可借数量不能超过馆藏总量
    availNum = (availNum < 0) ? 0 : (availNum > totalNum ? totalNum : availNum);
}

Book::~Book()
{
}

std::string Book::getType() const
{
    return "图书";
}

int Book::getBorrowDays() const
{
    return 30;
}

void Book::showInfo(std::ostream& os) const
{
    os << "  [图书] 《" << name << "》  编号：" << id << "\n"
       << "      ISBN：" << code << "    作者：" << author << "\n"
       << "      出版社：" << press << "    定价：" << money(price) << " 元    页数：" << pages << "\n"
       << "      馆藏 " << totalNum << " 本，可借 " << availNum << " 本，借期 " << getBorrowDays() << " 天\n";
}

std::string Book::serialize() const
{
    std::ostringstream oss;
    oss << getType() << SEP << id << SEP << name << SEP << code << SEP
        << totalNum << SEP << availNum << SEP
        << author << SEP << press << SEP << money(price) << SEP << pages;
    return oss.str();
}

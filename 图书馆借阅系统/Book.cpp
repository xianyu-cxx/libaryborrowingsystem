#include "Book.h"

#include <iomanip>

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
       << "      出版社：" << press << "    定价：" << std::fixed << std::setprecision(2)
       << price << " 元    页数：" << pages << "\n"
       << "      馆藏 " << totalNum << " 本，可借 " << availNum << " 本，借期 " << getBorrowDays() << " 天\n";
}

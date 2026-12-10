#pragma once
#include "Resource.h"

/*
 * Book.h —— 一般图书（继承自 Resource）
 * 在基类基础上增加：作者、出版社、定价、页数。
 */
class Book : public Resource
{
public:
    Book();
    Book(const std::string& id, const std::string& name, const std::string& isbn,
         int totalNum, const std::string& author, const std::string& press,
         double price, int pages);
    virtual ~Book();

    const std::string& getAuthor() const { return author; }
    const std::string& getPress() const { return press; }
    double getPrice() const { return price; }
    int getPages() const { return pages; }

    std::string getType() const override;              // "图书"
    void showInfo(std::ostream& os) const override;    // 显示图书信息
    int getBorrowDays() const override;                // 30 天

private:
    std::string author;
    std::string press;
    double price;
    int pages;
};

#pragma once
#include "Resource.h"

class Book : public Resource
{
public:
    Book();
    Book(const std::string& id, const std::string& name, const std::string& isbn,
         int totalNum, const std::string& author, const std::string& press,
         double price, int pages);
    Book(const std::string& id, const std::string& name, const std::string& isbn,
         int totalNum, int availNum, const std::string& author, const std::string& press,
         double price, int pages);
    virtual ~Book();

    const std::string& getAuthor() const { return author; }
    const std::string& getPress() const { return press; }
    double getPrice() const { return price; }
    int getPages() const { return pages; }

    std::string getType() const override;
    void showInfo(std::ostream& os) const override;
    int getBorrowDays() const override;
    std::string serialize() const override;

private:
    std::string author;
    std::string press;
    double price;
    int pages;
};

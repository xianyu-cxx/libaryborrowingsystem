#pragma once
#include "Resource.h"

/*
 * Book.h —— 一般图书（继承自 Resource）
 *
 * 在基类“编号、名称、馆藏数量”的基础上，
 * 增加图书特有的：作者、出版社、定价、页数，以及 ISBN 号（存在基类的 code 里）。
 */
class Book : public Resource
{
public:
    Book();
    // 新建图书时，可借数量默认等于馆藏总量
    Book(const std::string& id, const std::string& name, const std::string& isbn,
         int totalNum, const std::string& author, const std::string& press,
         double price, int pages);
    // 从文件读入时，可借数量和总量分别给出
    Book(const std::string& id, const std::string& name, const std::string& isbn,
         int totalNum, int availNum, const std::string& author, const std::string& press,
         double price, int pages);
    virtual ~Book();

    const std::string& getAuthor() const { return author; }
    const std::string& getPress() const { return press; }
    double getPrice() const { return price; }
    int getPages() const { return pages; }

    void setAuthor(const std::string& value) { author = value; }
    void setPress(const std::string& value) { press = value; }
    void setPrice(double value) { price = value; }
    void setPages(int value) { pages = value; }

    // ---- 重写基类的纯虚函数 ----
    std::string getType() const override;                        // 返回 "图书"
    void showInfo(std::ostream& os) const override;              // 显示图书信息
    int getBorrowDays() const override;                          // 图书可借 30 天
    std::string serialize() const override;                      // 保存成一行文本

private:
    std::string author;   // 作者
    std::string press;    // 出版社
    double price;         // 定价
    int pages;            // 页数
};

#pragma once
#include <string>
#include <iostream>

/*
 * Resource.h —— 图书资源基类（实验四：多态与虚函数）
 *
 * 图书馆里的资源有三种：一般图书、杂志、电子资源。
 * 它们有共同的数据（编号、名称、馆藏量），于是抽象出一个基类。
 *
 * 基类里的 getType / showInfo / getBorrowDays 都声明为纯虚函数（= 0），
 * 基类自己不知道具体怎么显示、能借多少天，必须由子类重写。
 * 这样 Resource 就成了“抽象类”，只能当接口用，不能直接 new。
 */
class Resource
{
public:
    Resource();
    Resource(const std::string& id, const std::string& name,
             const std::string& code, int totalNum);

    // 基类析构必须是虚函数，否则 delete 基类指针时子类析构不会被调用
    virtual ~Resource();

    const std::string& getId() const { return id; }
    const std::string& getName() const { return name; }
    const std::string& getCode() const { return code; }
    int getTotalNum() const { return totalNum; }
    int getAvailNum() const { return availNum; }

    void setName(const std::string& value) { name = value; }
    void setCode(const std::string& value) { code = value; }
    bool setTotalNum(int num);

    void addCount(int num);
    bool reduceCount(int num);
    bool borrowOne();
    bool giveBackOne();
    bool isAvailable() const { return availNum > 0; }

    // 三个纯虚函数：子类必须给出自己的实现
    virtual std::string getType() const = 0;
    virtual void showInfo(std::ostream& os) const = 0;
    virtual int getBorrowDays() const = 0;

protected:
    std::string id;       // 资源编号
    std::string name;     // 名称
    std::string code;     // ISBN / ISSN / 访问链接
    int totalNum;         // 馆藏总量
    int availNum;         // 可借数量
};

// 输出运算符重载：内部调用虚函数 showInfo，体现多态
std::ostream& operator<<(std::ostream& os, const Resource& resource);

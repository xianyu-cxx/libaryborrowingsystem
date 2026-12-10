#pragma once
#include <string>
#include <iostream>

/*
 * Resource.h —— 图书资源基类（实验三：继承与派生 的“父类”）
 *
 * 图书馆里的资源有很多种：一般图书、杂志、电子资源……
 * 它们有共同的属性（编号、名称、馆藏数量、可借数量），
 * 但显示信息的方式、借期长短又各不相同。
 * 所以把它们共同的部分抽成基类 Resource，让子类去继承。
 *
 * 【实验四·多态】getType / showInfo / getBorrowDays 三个函数在基类里
 * 声明为纯虚函数（= 0），基类自己给不出统一实现，必须由子类重写。
 * 这样 Resource 就成了“抽象类”，不能直接 new 一个 Resource 对象，
 * 但可以用 Resource* 指针指向各种子类对象，通过它调用这些函数时
 * 会根据对象的真实类型自动调用到对应子类的版本（动态绑定）。
 */
class Resource
{
public:
    Resource();
    Resource(const std::string& id, const std::string& name,
             const std::string& code, int totalNum);

    // 【实验四】基类析构函数必须声明为 virtual：
    // 否则 delete 一个“基类指针指向子类对象”时，子类析构函数不会被调用。
    virtual ~Resource();

    // ---- 基本操作：获取 ----
    const std::string& getId() const { return id; }
    const std::string& getName() const { return name; }
    const std::string& getCode() const { return code; }
    int getTotalNum() const { return totalNum; }
    int getAvailNum() const { return availNum; }

    // ---- 基本操作：修改 ----
    void setName(const std::string& value) { name = value; }
    void setCode(const std::string& value) { code = value; }

    // 直接修改馆藏总量：不能少于“已经借出去”的份数，否则逻辑就乱套了
    bool setTotalNum(int num)
    {
        const int borrowedCount = totalNum - availNum;
        if (num < 1 || num < borrowedCount)
            return false;
        totalNum = num;
        availNum = num - borrowedCount;
        return true;
    }

    // ---- 数量操作 ----
    void addCount(int num);          // 增加馆藏数量
    bool reduceCount(int num);       // 减少馆藏数量（只能减少“在馆”的部分）
    bool borrowOne();                // 借出一本，成功返回 true
    bool giveBackOne();              // 归还一本，成功返回 true
    bool isAvailable() const { return availNum > 0; }

    // ---- 多态接口（实验四）----
    virtual std::string getType() const = 0;                        // 资源类型名称
    virtual void showInfo(std::ostream& os) const = 0;              // 显示详细信息
    virtual int getBorrowDays() const = 0;                          // 每次最多可借多少天

    // ---- 文件存取（实验六）----
    virtual std::string serialize() const = 0;                      // 转成一行文本
    static Resource* createFromLine(const std::string& line);       // 由一行文本创建对象

    static constexpr char SEP = '|';   // 文件里各字段之间的分隔符

protected:
    std::string id;         // 资源编号（条码号），例如 B001
    std::string name;       // 资源名称
    std::string code;       // 图书的 ISBN、杂志的 ISSN、电子资源的链接
    int totalNum;           // 馆藏总量
    int availNum;           // 当前可借数量
};

// 输出运算符重载：cout << *resource; 会自动调用 showInfo，从而体现多态
std::ostream& operator<<(std::ostream& os, const Resource& resource);

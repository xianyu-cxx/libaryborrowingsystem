#pragma once
#include <string>
#include <iostream>

/*
 * Reader.h —— 借阅人基类（实验三/四：继承与多态）
 *
 * 学生和老师都是“借阅人”，都有：编号（学号/工号）、姓名、院系、
 * 登录密码、最多能借几本、当前已借几本。
 * 但两者的借期和逾期罚款标准不一样，所以把这些差异做成虚函数，
 * 由 Student 和 Teacher 各自重写。
 */
class Reader
{
public:
    Reader();
    Reader(const std::string& id, const std::string& name, const std::string& dept,
           const std::string& password, int maxBorrow);
    Reader(const std::string& id, const std::string& name, const std::string& dept,
           const std::string& password, int maxBorrow, int borrowed);

    virtual ~Reader();

    // ---- 基本操作：获取 ----
    const std::string& getId() const { return id; }
    const std::string& getName() const { return name; }
    const std::string& getDept() const { return dept; }
    int getMaxBorrow() const { return maxBorrow; }
    int getBorrowed() const { return borrowed; }

    // ---- 基本操作：修改 ----
    void setName(const std::string& value) { name = value; }
    void setDept(const std::string& value) { dept = value; }
    void setMaxBorrow(int value);
    void setPassword(const std::string& value) { password = value; }

    bool checkPassword(const std::string& value) const { return password == value; }

    // ---- 借阅数量控制 ----
    bool canBorrow() const { return borrowed < maxBorrow; }   // 还能不能再借
    bool borrowOne();                                         // 已借数量 +1
    bool giveBackOne();                                       // 已借数量 -1

    // ---- 多态接口 ----
    virtual std::string getType() const = 0;             // "学生" / "教师"
    virtual int getBorrowDays() const = 0;               // 允许借多少天
    virtual double getFinePerDay() const = 0;            // 逾期每天罚多少钱
    virtual void showInfo(std::ostream& os) const;       // 显示信息（子类可追加）
    virtual std::string serialize() const = 0;           // 保存成一行文本

    // ---- 文件存取（实验六）----
    static Reader* createFromLine(const std::string& line);
    static constexpr char SEP = '|';

protected:
    std::string id;         // 学号 / 工号
    std::string name;       // 姓名
    std::string dept;       // 院系
    std::string password;   // 登录密码
    int maxBorrow;          // 最多可同时借几本
    int borrowed;           // 当前已借几本
};

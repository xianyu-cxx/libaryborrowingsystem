#pragma once
#include "Resource.h"

/*
 * Magazine.h —— 杂志（继承自 Resource）
 *
 * 在基类的基础上，增加杂志特有的：ISSN 号、期号、出版单位。
 * 杂志的借期比图书短一些，这里是 15 天。
 */
class Magazine : public Resource
{
public:
    Magazine();
    Magazine(const std::string& id, const std::string& name, const std::string& issn,
             int totalNum, const std::string& issue, const std::string& press);
    Magazine(const std::string& id, const std::string& name, const std::string& issn,
             int totalNum, int availNum, const std::string& issue, const std::string& press);
    virtual ~Magazine();

    const std::string& getIssue() const { return issue; }
    const std::string& getPress() const { return press; }

    void setIssue(const std::string& value) { issue = value; }
    void setPress(const std::string& value) { press = value; }

    // ---- 重写基类的纯虚函数 ----
    std::string getType() const override;                        // 返回 "杂志"
    void showInfo(std::ostream& os) const override;
    int getBorrowDays() const override;                          // 杂志可借 15 天
    std::string serialize() const override;

private:
    std::string issue;   // 期号，例如 2026-10
    std::string press;   // 出版单位
};

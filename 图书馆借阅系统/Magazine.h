#pragma once
#include "Resource.h"

/*
 * Magazine.h —— 杂志（继承自 Resource）
 * 增加：ISSN、期号、出版单位；借期比图书短，15 天。
 */
class Magazine : public Resource
{
public:
    Magazine();
    Magazine(const std::string& id, const std::string& name, const std::string& issn,
             int totalNum, const std::string& issue, const std::string& press);
    virtual ~Magazine();

    const std::string& getIssue() const { return issue; }
    const std::string& getPress() const { return press; }

    std::string getType() const override;              // "杂志"
    void showInfo(std::ostream& os) const override;
    int getBorrowDays() const override;                // 15 天

private:
    std::string issue;
    std::string press;
};

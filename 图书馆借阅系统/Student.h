#pragma once
#include "Reader.h"

/*
 * Student.h —— 学生借阅人（继承自 Reader）
 *
 * 学生特有的信息：专业。
 * 借期 30 天，逾期每天罚款 0.20 元，最多同时借 5 本（数量在构造时传入）。
 */
class Student : public Reader
{
public:
    Student();
    Student(const std::string& id, const std::string& name, const std::string& dept,
            const std::string& password, int maxBorrow, const std::string& major);
    Student(const std::string& id, const std::string& name, const std::string& dept,
            const std::string& password, int maxBorrow, int borrowed,
            const std::string& major);
    virtual ~Student();

    const std::string& getMajor() const { return major; }
    void setMajor(const std::string& value) { major = value; }

    std::string getType() const override;                 // "学生"
    int getBorrowDays() const override;                   // 30 天
    double getFinePerDay() const override;                // 0.20 元/天
    void showInfo(std::ostream& os) const override;       // 先显示共同信息，再补充专业
    std::string serialize() const override;

private:
    std::string major;   // 专业
};

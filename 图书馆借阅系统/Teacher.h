#pragma once
#include "Reader.h"

/*
 * Teacher.h —— 教师借阅人（继承自 Reader）
 *
 * 教师特有的信息：职称。
 * 借期 60 天，逾期每天罚款 0.10 元，最多同时借 10 本。
 */
class Teacher : public Reader
{
public:
    Teacher();
    Teacher(const std::string& id, const std::string& name, const std::string& dept,
            const std::string& password, int maxBorrow, const std::string& title);
    Teacher(const std::string& id, const std::string& name, const std::string& dept,
            const std::string& password, int maxBorrow, int borrowed,
            const std::string& title);
    virtual ~Teacher();

    const std::string& getTitle() const { return title; }
    void setTitle(const std::string& value) { title = value; }

    std::string getType() const override;                 // "教师"
    int getBorrowDays() const override;                   // 60 天
    double getFinePerDay() const override;                // 0.10 元/天
    void showInfo(std::ostream& os) const override;
    std::string serialize() const override;

private:
    std::string title;   // 职称
};

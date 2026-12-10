#pragma once
#include "Resource.h"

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

    std::string getType() const override;
    void showInfo(std::ostream& os) const override;
    int getBorrowDays() const override;
    std::string serialize() const override;

private:
    std::string issue;
    std::string press;
};

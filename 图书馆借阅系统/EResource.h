#pragma once
#include "Resource.h"

class EResource : public Resource
{
public:
    EResource();
    EResource(const std::string& id, const std::string& name, const std::string& link,
              int totalNum, const std::string& validUntil, const std::string& format);
    EResource(const std::string& id, const std::string& name, const std::string& link,
              int totalNum, int availNum, const std::string& validUntil, const std::string& format);
    virtual ~EResource();

    const std::string& getValidUntil() const { return validUntil; }
    const std::string& getFormat() const { return format; }

    std::string getType() const override;
    void showInfo(std::ostream& os) const override;
    int getBorrowDays() const override;
    std::string serialize() const override;

private:
    std::string validUntil;
    std::string format;
};

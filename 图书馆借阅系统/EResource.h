#pragma once
#include "Resource.h"

/*
 * EResource.h —— 电子资源（继承自 Resource）
 * 增加：访问链接、有效期、文件格式；借期最短，7 天。
 */
class EResource : public Resource
{
public:
    EResource();
    EResource(const std::string& id, const std::string& name, const std::string& link,
              int totalNum, const std::string& validUntil, const std::string& format);
    virtual ~EResource();

    const std::string& getValidUntil() const { return validUntil; }
    const std::string& getFormat() const { return format; }

    std::string getType() const override;              // "电子资源"
    void showInfo(std::ostream& os) const override;
    int getBorrowDays() const override;                // 7 天

private:
    std::string validUntil;
    std::string format;
};

#pragma once
#include "Resource.h"

/*
 * EResource.h —— 电子资源（继承自 Resource）
 *
 * 电子资源没有“册数”的概念，借阅其实是“授权访问”。
 * 为了和图书、杂志统一管理，这里沿用“馆藏数量 / 可借数量”，
 * 表示同时可以借给多少人使用。
 * 额外增加：访问链接、有效期、文件格式，借期最短，只有 7 天。
 */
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

    void setValidUntil(const std::string& value) { validUntil = value; }
    void setFormat(const std::string& value) { format = value; }

    // ---- 重写基类的纯虚函数 ----
    std::string getType() const override;                        // 返回 "电子资源"
    void showInfo(std::ostream& os) const override;
    int getBorrowDays() const override;                          // 电子资源可借 7 天
    std::string serialize() const override;

private:
    std::string validUntil;   // 有效期，例如 2028-12
    std::string format;       // 文件格式，例如 PDF / EPUB
};

#include "EResource.h"
#include "TextUtil.h"

#include <sstream>

EResource::EResource()
    : Resource(), validUntil(""), format("")
{
}

EResource::EResource(const std::string& id, const std::string& name, const std::string& link,
                     int totalNum, const std::string& validUntil, const std::string& format)
    : Resource(id, name, link, totalNum), validUntil(validUntil), format(format)
{
}

EResource::EResource(const std::string& id, const std::string& name, const std::string& link,
                     int totalNum, int availNum, const std::string& validUntil, const std::string& format)
    : Resource(id, name, link, totalNum), validUntil(validUntil), format(format)
{
    availNum = (availNum < 0) ? 0 : (availNum > totalNum ? totalNum : availNum);
}

EResource::~EResource()
{
}

std::string EResource::getType() const
{
    return "电子资源";
}

int EResource::getBorrowDays() const
{
    return 7;
}

void EResource::showInfo(std::ostream& os) const
{
    os << "  [电子资源] 《" << name << "》  编号：" << id << "\n"
       << "      访问地址：" << code << "\n"
       << "      格式：" << format << "    有效期至：" << validUntil << "\n"
       << "      授权数量 " << totalNum << "，可借 " << availNum << "，借期 " << getBorrowDays() << " 天\n";
}

std::string EResource::serialize() const
{
    std::ostringstream oss;
    oss << getType() << SEP << id << SEP << name << SEP << code << SEP
        << totalNum << SEP << availNum << SEP << validUntil << SEP << format;
    return oss.str();
}

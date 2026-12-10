#include "Date.h"

#include <ctime>
#include <cstdio>
#include <cstdlib>

Date::Date() : year(1970), month(1), day(1)
{
}

Date::Date(int y, int m, int d) : year(y), month(m), day(d)
{
}

// 用 "YYYY-MM-DD" 构造。解析失败时把日期置为 0，这样 isValid() 会返回 false
Date::Date(const std::string& text) : year(0), month(0), day(0)
{
    if (text.size() >= 10 && text[4] == '-' && text[7] == '-')
    {
        year = std::atoi(text.substr(0, 4).c_str());
        month = std::atoi(text.substr(5, 2).c_str());
        day = std::atoi(text.substr(8, 2).c_str());
    }
}

bool Date::isLeapYear(int y)
{
    return (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
}

int Date::daysInMonth(int y, int m)
{
    static const int table[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (m < 1 || m > 12)
        return 0;
    if (m == 2 && isLeapYear(y))
        return 29;
    return table[m - 1];
}

bool Date::isValid() const
{
    if (year < 1900 || year > 2100)
        return false;
    if (month < 1 || month > 12)
        return false;
    if (day < 1 || day > daysInMonth(year, month))
        return false;
    return true;
}

std::string Date::toString() const
{
    char buffer[32] = { 0 };
    std::snprintf(buffer, sizeof(buffer), "%04d-%02d-%02d", year, month, day);
    return std::string(buffer);
}

// “第几天”的换算公式（公历，1970 年前后都适用）
long long Date::toSerial() const
{
    int y = year;
    int m = month;
    const int d = day;

    y -= (m <= 2) ? 1 : 0;
    const int era = (y >= 0 ? y : y - 399) / 400;
    const int yoe = y - era * 400;                       // [0, 399]
    const int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;  // [0, 365]
    const int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;           // [0, 146096]
    return static_cast<long long>(era) * 146097 + doe;
}

Date Date::fromSerial(long long serial)
{
    // 注意：toSerial() 里没有减 719468 这个偏移量，所以这里也直接用 serial，
    // 两个函数必须是“配套”的，否则算出来的日期会整体偏移。
    long long z = serial;
    const long long era = (z >= 0 ? z : z - 146096) / 146097;
    const long long doe = z - era * 146097;                          // [0, 146096]
    const long long yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const long long y = yoe + era * 400;
    const long long doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const long long mp = (5 * doy + 2) / 153;
    const long long d = doy - (153 * mp + 2) / 5 + 1;
    const long long m = mp + (mp < 10 ? 3 : -9);
    return Date(static_cast<int>(y + (m <= 2 ? 1 : 0)),
                static_cast<int>(m),
                static_cast<int>(d));
}

bool Date::operator<(const Date& other) const { return toSerial() < other.toSerial(); }
bool Date::operator<=(const Date& other) const { return toSerial() <= other.toSerial(); }
bool Date::operator>(const Date& other) const { return toSerial() > other.toSerial(); }
bool Date::operator>=(const Date& other) const { return toSerial() >= other.toSerial(); }
bool Date::operator==(const Date& other) const { return toSerial() == other.toSerial(); }
bool Date::operator!=(const Date& other) const { return toSerial() != other.toSerial(); }

int Date::operator-(const Date& other) const
{
    return static_cast<int>(toSerial() - other.toSerial());
}

Date Date::operator+(int days) const
{
    return fromSerial(toSerial() + days);
}

Date Date::today()
{
    std::time_t now = std::time(nullptr);
    std::tm local = {};
#ifdef _MSC_VER
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    return Date(local.tm_year + 1900, local.tm_mon + 1, local.tm_mday);
}

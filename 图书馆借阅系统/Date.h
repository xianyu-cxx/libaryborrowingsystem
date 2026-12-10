#pragma once
#include <string>

/*
 * Date.h —— 日期类
 *
 * 借书、还书、逾期判断都要和日期打交道，所以单独抽一个 Date 类。
 * 这里顺带演示了“运算符重载”：
 *   - 两个日期相减，得到相差多少天：  int days = d1 - d2;
 *   - 日期加减若干天：                Date d2 = d1 + 30;
 *   - 日期的比较：                    if (d1 < d2) ...
 */
class Date
{
public:
    Date();                                   // 默认构造：1970-01-01
    Date(int y, int m, int d);                // 用年月日构造
    explicit Date(const std::string& text);   // 用 "2026-10-19" 这样的字符串构造

    bool isValid() const;                     // 日期是否合法（例如 2026-02-30 不合法）

    int getYear() const { return year; }
    int getMonth() const { return month; }
    int getDay() const { return day; }

    std::string toString() const;             // 转成 "YYYY-MM-DD" 形式的字符串

    // ---- 比较运算符 ----
    bool operator<(const Date& other) const;
    bool operator<=(const Date& other) const;
    bool operator>(const Date& other) const;
    bool operator>=(const Date& other) const;
    bool operator==(const Date& other) const;
    bool operator!=(const Date& other) const;

    // ---- 日期运算 ----
    int operator-(const Date& other) const;   // 两个日期相差的天数（this - other）
    Date operator+(int days) const;           // 往后（或往前）推若干天

    static Date today();                      // 取系统当前日期
    static bool isLeapYear(int y);            // 是否闰年
    static int daysInMonth(int y, int m);     // 某年某月有多少天

private:
    // 把日期换算成“从公元 1 年 1 月 1 日起的第几天”，方便做加减和比较
    long long toSerial() const;
    static Date fromSerial(long long serial);

    int year = 1970;
    int month = 1;
    int day = 1;
};

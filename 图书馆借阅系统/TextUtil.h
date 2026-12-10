#pragma once
#include <string>
#include <vector>
#include <cctype>
#include <cstdio>
#include <cstdlib>

/*
 * TextUtil.h —— 处理文本的小工具（全部写成 inline，直接包含即可使用）
 *
 * 主要用途：
 *   1. 把保存到文件里的一行文本按 '|' 切开；
 *   2. 去掉字符串首尾的空格；
 *   3. 关键字搜索时忽略大小写；
 *   4. 把字符串安全地转成数字（转换失败不会让程序崩溃）。
 */

// 把一行文本按分隔符切开，例如 "图书|B001|书名" → {"图书", "B001", "书名"}
inline std::vector<std::string> splitLine(const std::string& line, char sep = '|')
{
    std::vector<std::string> parts;
    std::string current;
    for (char ch : line)
    {
        if (ch == sep)
        {
            parts.push_back(current);
            current.clear();
        }
        else
        {
            current.push_back(ch);
        }
    }
    parts.push_back(current);
    return parts;
}

// 去掉首尾的空白字符（空格、制表符、回车等）
inline std::string trim(const std::string& text)
{
    size_t begin = 0;
    size_t end = text.size();
    while (begin < end && std::isspace(static_cast<unsigned char>(text[begin])))
        ++begin;
    while (end > begin && std::isspace(static_cast<unsigned char>(text[end - 1])))
        --end;
    return text.substr(begin, end - begin);
}

// 转成小写（只处理英文字母，够用于关键字搜索）
inline std::string toLowerText(std::string text)
{
    for (char& ch : text)
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return text;
}

// haystack 中是否包含 needle（忽略大小写）
inline bool containsText(const std::string& haystack, const std::string& needle)
{
    if (needle.empty())
        return true;
    return toLowerText(haystack).find(toLowerText(needle)) != std::string::npos;
}

// 安全的字符串转整数：转换失败就返回默认值
inline int toInt(const std::string& text, int defaultValue = 0)
{
    try
    {
        return std::stoi(trim(text));
    }
    catch (...)
    {
        return defaultValue;
    }
}

// 安全的字符串转浮点数：转换失败就返回默认值
inline double toDouble(const std::string& text, double defaultValue = 0.0)
{
    try
    {
        return std::stod(trim(text));
    }
    catch (...)
    {
        return defaultValue;
    }
}

// 把金额格式化成两位小数，例如 59.8 → "59.80"
inline std::string money(double value)
{
    char buffer[32] = { 0 };
    std::snprintf(buffer, sizeof(buffer), "%.2f", value);
    return std::string(buffer);
}

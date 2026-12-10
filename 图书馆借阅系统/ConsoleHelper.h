#pragma once
#include <iostream>
#include <string>
#include <limits>

/*
 * ConsoleHelper.h —— 控制台输入输出的小工具
 *
 * 直接调用 cin >> x 有两个毛病：
 *   1. 用户输入字母时，cin 会进入错误状态，后面所有输入都失效；
 *   2. 输入后留下的换行符会干扰下一次读取。
 * 这里把“清空缓冲区 + 重新询问”的逻辑统一包起来，主程序写起来就干净了。
 */

// 清空输入缓冲区里剩下的字符
inline void clearInput()
{
    std::cin.clear();
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}

// 读入整行文字（可以包含空格）
inline std::string readLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string text;
    std::getline(std::cin, text);
    return text;
}

// 读入一个整数，并且要求它落在 [low, high] 范围内；输错会一直追问
inline int readInt(const std::string& prompt, int low, int high)
{
    while (true)
    {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value)
        {
            if (value >= low && value <= high)
            {
                clearInput();
                return value;
            }
            std::cout << "  输入超出范围（" << low << " ~ " << high << "），请重新输入。\n";
        }
        else
        {
            std::cout << "  输入格式不正确，请输入一个整数。\n";
        }
        clearInput();
    }
}

// 读入一个浮点数，并且要求它落在 [low, high] 范围内
inline double readDouble(const std::string& prompt, double low, double high)
{
    while (true)
    {
        std::cout << prompt;
        double value = 0.0;
        if (std::cin >> value)
        {
            if (value >= low && value <= high)
            {
                clearInput();
                return value;
            }
            std::cout << "  输入超出范围（" << low << " ~ " << high << "），请重新输入。\n";
        }
        else
        {
            std::cout << "  输入格式不正确，请输入一个数字。\n";
        }
        clearInput();
    }
}

// 读入 y / n
inline bool readYesNo(const std::string& prompt)
{
    while (true)
    {
        std::string text = readLine(prompt);
        if (!text.empty())
        {
            const char ch = text[0];
            if (ch == 'y' || ch == 'Y' || ch == '1' || ch == '是')
                return true;
            if (ch == 'n' || ch == 'N' || ch == '0' || ch == '否')
                return false;
        }
        std::cout << "  请输入 y 或 n。\n";
    }
}

// 打印一条分隔线加标题
inline void printTitle(const std::string& title)
{
    std::cout << "\n============================================================\n"
              << "  " << title << "\n"
              << "============================================================\n";
}

// 打印一条细分隔线
inline void printLine()
{
    std::cout << "------------------------------------------------------------\n";
}

// 暂停，等用户按回车
inline void pauseScreen()
{
    std::cout << "\n按回车键继续...";
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}

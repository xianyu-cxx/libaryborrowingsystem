#include <iostream>
#include <string>
#include <limits>

#include "Library.h"
#include "Book.h"
#include "Magazine.h"
#include "EResource.h"

using std::cin;
using std::cout;
using std::string;

/*
 * main.cpp —— 实验六：在实验五的基础上增加文件存取
 *
 * 启动时先 loadAll() 读 data\resources.txt；
 * 文件不存在就写入示例数据；
 * 每次增删改之后和退出时都保存，关掉程序再打开数据还在。
 */

int readInt(const string& prompt, int low, int high)
{
    while (true)
    {
        cout << prompt;
        int value = 0;
        if (cin >> value)
        {
            if (value >= low && value <= high)
            {
                cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
                return value;
            }
            cout << "  输入超出范围，请重新输入。\n";
        }
        else
        {
            cout << "  输入格式不正确，请输入整数。\n";
        }
        cin.clear();
        cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
    }
}

string readText(const string& prompt)
{
    cout << prompt;
    string text;
    std::getline(cin, text);
    return text;
}

void printTitle(const string& title)
{
    cout << "\n============================================================\n"
         << "  " << title << "\n"
         << "============================================================\n";
}

void addResourceUI(Library& library)
{
    printTitle("添加资源");
    cout << "  1. 图书\n  2. 杂志\n  3. 电子资源\n  0. 取消\n";
    int type = readInt("请选择资源类型：", 0, 3);
    if (type == 0)
        return;

    string id = readText("资源编号：");
    if (library.findResource(id) != nullptr)
    {
        cout << "  编号已存在，添加失败。\n";
        return;
    }

    string name = readText("资源名称：");
    int total = readInt("馆藏数量（1~999）：", 1, 999);

    Resource* resource = nullptr;
    if (type == 1)
    {
        string isbn = readText("ISBN：");
        string author = readText("作者：");
        string press = readText("出版社：");
        cout << "定价：";
        double price = 0.0;
        cin >> price;
        cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        int pages = readInt("页数：", 1, 99999);
        resource = new Book(id, name, isbn, total, author, press, price, pages);
    }
    else if (type == 2)
    {
        string issn = readText("ISSN：");
        string issue = readText("期号：");
        string press = readText("出版单位：");
        resource = new Magazine(id, name, issn, total, issue, press);
    }
    else
    {
        string link = readText("访问链接：");
        string validUntil = readText("有效期：");
        string format = readText("文件格式：");
        resource = new EResource(id, name, link, total, validUntil, format);
    }

    if (library.addResource(resource))
    {
        library.saveAll();
        cout << "\n添加成功，已写入文件！\n";
        cout << *resource;
    }
    else
    {
        delete resource;
        cout << "\n添加失败（编号重复）。\n";
    }
}

void changeCountUI(Library& library, bool increase)
{
    printTitle(increase ? "增加资源数量" : "减少资源数量");
    string id = readText("资源编号：");
    Resource* resource = library.findResource(id);
    if (resource == nullptr)
    {
        cout << "  没有找到该资源。\n";
        return;
    }

    cout << "  当前馆藏 " << resource->getTotalNum()
         << " 份，可借 " << resource->getAvailNum() << " 份\n";
    int num = readInt("数量：", 1, 999);

    if (increase)
    {
        resource->addCount(num);
        cout << "  增加成功。\n";
    }
    else if (resource->reduceCount(num))
    {
        cout << "  减少成功。\n";
    }
    else
    {
        cout << "  减少失败：可借数量不足。\n";
    }

    library.saveAll();
    cout << *resource;
}

int main()
{
    Library library("星辰图书馆", "data");

    // 启动：有文件就读，没有就写示例数据
    if (library.loadAll())
    {
        cout << "已从 data\\resources.txt 读取 " << library.getCount() << " 种资源。\n";
    }
    else
    {
        cout << "没有找到数据文件，正在创建示例数据...\n";
        library.seedDemoData();
        library.saveAll();
    }

    while (true)
    {
        printTitle("图书资源管理系统 —— " + library.getName());
        cout << "   1. 显示全部资源      2. 添加资源\n"
             << "   3. 删除资源          4. 增加资源数量\n"
             << "   5. 减少资源数量      6. 借阅资源\n"
             << "   7. 归还资源          0. 保存并退出\n";

        int choice = readInt("请选择：", 0, 7);
        if (choice == 0)
        {
            library.saveAll();
            cout << "\n数据已保存，感谢使用，再见！\n";
            break;
        }

        switch (choice)
        {
        case 1:
            library.showAll();
            break;
        case 2:
            addResourceUI(library);
            break;
        case 3:
        {
            printTitle("删除资源");
            string id = readText("请输入资源编号：");
            string message;
            if (library.removeResource(id, message))
            {
                library.saveAll();
                cout << "\n" << message << "\n";
            }
            else
            {
                cout << "\n删除失败：" << message << "\n";
            }
            break;
        }
        case 4:
            changeCountUI(library, true);
            break;
        case 5:
            changeCountUI(library, false);
            break;
        case 6:
        {
            printTitle("借阅资源");
            string id = readText("资源编号：");
            string who = readText("借阅人姓名：");
            string message;
            if (library.borrowResource(id, who, message))
            {
                library.saveAll();
                cout << "\n" << message << "\n";
            }
            else
            {
                cout << "\n借阅失败：" << message << "\n";
            }
            break;
        }
        case 7:
        {
            printTitle("归还资源");
            string id = readText("资源编号：");
            string message;
            if (library.returnResource(id, message))
            {
                library.saveAll();
                cout << "\n" << message << "\n";
            }
            else
            {
                cout << "\n归还失败：" << message << "\n";
            }
            break;
        }
        default:
            break;
        }

        cout << "\n按回车键继续...";
        cin.get();
    }

    return 0;
}

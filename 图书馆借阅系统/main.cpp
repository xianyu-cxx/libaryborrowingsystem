#include <iostream>
#include <string>

#include "ConsoleHelper.h"
#include "TextUtil.h"
#include "Library.h"
#include "Book.h"
#include "Magazine.h"
#include "EResource.h"
#include "Student.h"
#include "Teacher.h"

using std::cout;
using std::string;

/*
 * main.cpp —— 程序入口和所有界面菜单
 *
 * 整个程序分成两个身份：
 *   管理员：管理资源（增、删、改、查）和借阅人
 *   读者  ：查书、借书、还书、看自己的借阅记录
 * 真正的数据都放在 Library 类里，main.cpp 只负责“显示菜单 + 收集输入 + 调用 Library”。
 */

namespace
{
// 管理员账号密码（写死在程序里，够本实验演示用）
const string ADMIN_ACCOUNT = "admin";
const string ADMIN_PASSWORD = "admin123";

// 读入一行非空文字
string askNonEmpty(const string& prompt)
{
    while (true)
    {
        const string text = trim(readLine(prompt));
        if (!text.empty())
            return text;
        cout << "  内容不能为空，请重新输入。\n";
    }
}

// ------------------------------------------------------------
//  资源：添加、修改、删除、增减数量
// ------------------------------------------------------------

void addResourceUI(Library& library)
{
    printTitle("添加资源");
    cout << "  1. 图书\n  2. 杂志\n  3. 电子资源\n  0. 取消\n";
    const int type = readInt("请选择资源类型：", 0, 3);
    if (type == 0)
        return;

    const string id = askNonEmpty("资源编号（例如 B006）：");
    if (library.findResource(id) != nullptr)
    {
        cout << "  编号 " << id << " 已经存在，添加失败。\n";
        return;
    }

    const string name = askNonEmpty("资源名称：");
    const int total = readInt("馆藏数量（1 ~ 999）：", 1, 999);

    Resource* resource = nullptr;
    if (type == 1)
    {
        const string isbn = askNonEmpty("ISBN 号：");
        const string author = askNonEmpty("作者：");
        const string press = askNonEmpty("出版社：");
        const double price = readDouble("定价（元）：", 0.0, 9999.0);
        const int pages = readInt("页数：", 1, 99999);
        resource = new Book(id, name, isbn, total, author, press, price, pages);
    }
    else if (type == 2)
    {
        const string issn = askNonEmpty("ISSN 号：");
        const string issue = askNonEmpty("期号（例如 2026-11）：");
        const string press = askNonEmpty("出版单位：");
        resource = new Magazine(id, name, issn, total, issue, press);
    }
    else
    {
        const string link = askNonEmpty("访问链接：");
        const string validUntil = askNonEmpty("有效期（例如 2028-12）：");
        const string format = askNonEmpty("文件格式（例如 PDF / EPUB）：");
        resource = new EResource(id, name, link, total, validUntil, format);
    }

    if (library.addResource(resource))
    {
        cout << "\n添加成功！\n";
        cout << *resource;
        library.saveAll();
    }
    else
    {
        delete resource;   // 添加失败，指针还归调用者管，必须自己释放
        cout << "\n添加失败，请检查资源编号是否重复。\n";
    }
}

// 修改某一类资源“特有”的字段：用 dynamic_cast 判断对象真实类型
void editResourceExtra(Resource* resource)
{
    if (Book* book = dynamic_cast<Book*>(resource))
    {
        cout << "  1. 作者\n  2. 出版社\n  3. 定价\n  4. 页数\n  0. 返回\n";
        const int choice = readInt("请选择：", 0, 4);
        switch (choice)
        {
        case 1: book->setAuthor(askNonEmpty("新作者：")); break;
        case 2: book->setPress(askNonEmpty("新出版社：")); break;
        case 3: book->setPrice(readDouble("新定价（元）：", 0.0, 9999.0)); break;
        case 4: book->setPages(readInt("新页数：", 1, 99999)); break;
        default: break;
        }
    }
    else if (Magazine* magazine = dynamic_cast<Magazine*>(resource))
    {
        cout << "  1. 期号\n  2. 出版单位\n  0. 返回\n";
        const int choice = readInt("请选择：", 0, 2);
        if (choice == 1)
            magazine->setIssue(askNonEmpty("新期号："));
        else if (choice == 2)
            magazine->setPress(askNonEmpty("新出版单位："));
    }
    else if (EResource* eresource = dynamic_cast<EResource*>(resource))
    {
        cout << "  1. 有效期\n  2. 文件格式\n  0. 返回\n";
        const int choice = readInt("请选择：", 0, 2);
        if (choice == 1)
            eresource->setValidUntil(askNonEmpty("新有效期："));
        else if (choice == 2)
            eresource->setFormat(askNonEmpty("新文件格式："));
    }
}

void modifyResourceUI(Library& library)
{
    printTitle("修改资源信息");
    const string id = askNonEmpty("请输入要修改的资源编号：");
    Resource* resource = library.findResource(id);
    if (resource == nullptr)
    {
        cout << "  没有找到编号为 " << id << " 的资源。\n";
        return;
    }

    cout << "\n当前信息：\n";
    cout << *resource;

    bool editing = true;
    while (editing)
    {
        cout << "\n  1. 修改名称\n"
             << "  2. 修改标识号（ISBN / ISSN / 链接）\n"
             << "  3. 修改馆藏数量\n"
             << "  4. 修改该类型特有的信息\n"
             << "  0. 完成修改\n";
        const int choice = readInt("请选择：", 0, 4);
        switch (choice)
        {
        case 1:
            resource->setName(askNonEmpty("新名称："));
            break;
        case 2:
            resource->setCode(askNonEmpty("新标识号："));
            break;
        case 3:
        {
            const int total = readInt("新的馆藏总量：", 1, 999);
            const int borrowedCount = resource->getTotalNum() - resource->getAvailNum();
            if (!resource->setTotalNum(total))
                cout << "  修改失败：总量不能小于已经借出去的 " << borrowedCount << " 份。\n";
            else
                cout << "  馆藏数量已更新。\n";
            break;
        }
        case 4:
            editResourceExtra(resource);
            break;
        case 0:
            editing = false;
            break;
        default:
            break;
        }
    }

    library.saveAll();
    cout << "\n修改后的信息：\n";
    cout << *resource;
}

void deleteResourceUI(Library& library)
{
    printTitle("删除资源");
    const string id = askNonEmpty("请输入要删除的资源编号：");
    string message;
    if (library.removeResource(id, message))
        cout << "\n" << message << "\n";
    else
        cout << "\n删除失败：" << message << "\n";
    library.saveAll();
}

void changeResourceCountUI(Library& library, bool increase)
{
    printTitle(increase ? "增加资源数量" : "减少资源数量");
    const string id = askNonEmpty("请输入资源编号：");
    Resource* resource = library.findResource(id);
    if (resource == nullptr)
    {
        cout << "  没有找到该资源。\n";
        return;
    }

    cout << "\n当前馆藏：" << resource->getTotalNum()
         << " 份，可借：" << resource->getAvailNum() << " 份\n";

    if (increase)
    {
        const int num = readInt("要增加的数量：", 1, 999);
        resource->addCount(num);
        cout << "\n增加成功，现在馆藏 " << resource->getTotalNum()
             << " 份，可借 " << resource->getAvailNum() << " 份。\n";
    }
    else
    {
        const int num = readInt("要减少的数量：", 1, 999);
        if (resource->reduceCount(num))
            cout << "\n减少成功，现在馆藏 " << resource->getTotalNum()
                 << " 份，可借 " << resource->getAvailNum() << " 份。\n";
        else
            cout << "\n减少失败：可借数量只有 " << resource->getAvailNum()
                 << " 份，不能减少 " << num << " 份。\n";
    }
    library.saveAll();
}

// ------------------------------------------------------------
//  借阅人：添加、修改
// ------------------------------------------------------------

void addReaderUI(Library& library)
{
    printTitle("添加借阅人");
    cout << "  1. 学生\n  2. 教师\n  0. 取消\n";
    const int type = readInt("请选择：", 0, 2);
    if (type == 0)
        return;

    const string id = askNonEmpty(type == 1 ? "学号：" : "工号：");
    if (library.findReader(id) != nullptr)
    {
        cout << "  编号 " << id << " 已经存在，添加失败。\n";
        return;
    }

    const string name = askNonEmpty("姓名：");
    const string dept = askNonEmpty("院系：");
    const int maxBorrow = readInt("最多可借数量（1 ~ 20）：", 1, 20);

    Reader* reader = nullptr;
    if (type == 1)
    {
        const string major = askNonEmpty("专业：");
        reader = new Student(id, name, dept, "123456", maxBorrow, major);
    }
    else
    {
        const string title = askNonEmpty("职称：");
        reader = new Teacher(id, name, dept, "123456", maxBorrow, title);
    }

    if (library.addReader(reader))
    {
        cout << "\n添加成功！（初始密码为 123456，请提醒对方及时修改）\n";
        reader->showInfo(cout);
        library.saveAll();
    }
    else
    {
        delete reader;
        cout << "\n添加失败，请检查编号是否重复。\n";
    }
}

void editReaderExtra(Reader* reader)
{
    if (Student* student = dynamic_cast<Student*>(reader))
    {
        student->setMajor(askNonEmpty("新专业："));
    }
    else if (Teacher* teacher = dynamic_cast<Teacher*>(reader))
    {
        teacher->setTitle(askNonEmpty("新职称："));
    }
}

void modifyReaderUI(Library& library)
{
    printTitle("修改借阅人信息");
    const string id = askNonEmpty("请输入学号 / 工号：");
    Reader* reader = library.findReader(id);
    if (reader == nullptr)
    {
        cout << "  没有找到该借阅人。\n";
        return;
    }

    cout << "\n当前信息：\n";
    reader->showInfo(cout);

    bool editing = true;
    while (editing)
    {
        cout << "\n  1. 修改姓名\n"
             << "  2. 修改院系\n"
             << "  3. 修改最多可借数量\n"
             << "  4. 修改专业 / 职称\n"
             << "  5. 重置密码为 123456\n"
             << "  0. 完成修改\n";
        const int choice = readInt("请选择：", 0, 5);
        switch (choice)
        {
        case 1:
            reader->setName(askNonEmpty("新姓名："));
            break;
        case 2:
            reader->setDept(askNonEmpty("新院系："));
            break;
        case 3:
            reader->setMaxBorrow(readInt("新的最多可借数量：", 1, 20));
            break;
        case 4:
            editReaderExtra(reader);
            break;
        case 5:
            reader->setPassword("123456");
            cout << "  密码已重置为 123456。\n";
            break;
        case 0:
            editing = false;
            break;
        default:
            break;
        }
    }

    library.saveAll();
    cout << "\n修改后的信息：\n";
    reader->showInfo(cout);
}

void deleteReaderUI(Library& library)
{
    printTitle("删除借阅人");
    const string id = askNonEmpty("请输入学号 / 工号：");
    string message;
    if (library.removeReader(id, message))
        cout << "\n" << message << "\n";
    else
        cout << "\n删除失败：" << message << "\n";
    library.saveAll();
}

// ------------------------------------------------------------
//  菜单
// ------------------------------------------------------------

void adminMenu(Library& library)
{
    while (true)
    {
        printTitle("管理员菜单 —— " + library.getName());
        cout << "   1. 查看全部资源          2. 按关键字搜索资源\n"
             << "   3. 添加资源              4. 修改资源信息\n"
             << "   5. 删除资源              6. 增加资源数量\n"
             << "   7. 减少资源数量          8. 查看全部借阅人\n"
             << "   9. 添加借阅人           10. 修改借阅人信息\n"
             << "  11. 删除借阅人           12. 查看全部借阅记录\n"
             << "  13. 查看逾期未还         14. 数据统计\n"
             << "   0. 退出登录\n";

        const int choice = readInt("请选择：", 0, 14);
        if (choice == 0)
            return;

        switch (choice)
        {
        case 1:
            library.showAllResources();
            break;
        case 2:
        {
            const string keyword = askNonEmpty("请输入编号 / 书名 / ISBN 中的关键字：");
            const std::vector<Resource*> result = library.searchResources(keyword);
            cout << "\n共找到 " << result.size() << " 条结果：\n";
            for (const Resource* resource : result)
            {
                cout << *resource;
                cout << "\n";
            }
            break;
        }
        case 3: addResourceUI(library); break;
        case 4: modifyResourceUI(library); break;
        case 5: deleteResourceUI(library); break;
        case 6: changeResourceCountUI(library, true); break;
        case 7: changeResourceCountUI(library, false); break;
        case 8: library.showAllReaders(); break;
        case 9: addReaderUI(library); break;
        case 10: modifyReaderUI(library); break;
        case 11: deleteReaderUI(library); break;
        case 12: library.showAllRecords(); break;
        case 13: library.showOverdue(); break;
        case 14: library.showStatistics(); break;
        default: break;
        }
        pauseScreen();
    }
}

void adminLogin(Library& library)
{
    printTitle("管理员登录");
    for (int attempt = 1; attempt <= 3; ++attempt)
    {
        const string account = askNonEmpty("账号：");
        const string password = askNonEmpty("密码：");
        if (account == ADMIN_ACCOUNT && password == ADMIN_PASSWORD)
        {
            cout << "\n登录成功，欢迎管理员！\n";
            adminMenu(library);
            return;
        }
        cout << "  账号或密码错误，请重试（第 " << attempt << " 次，共 3 次机会）。\n";
    }
    cout << "  连续输错 3 次，返回主菜单。\n";
}

void readerMenu(Library& library, Reader* reader)
{
    while (true)
    {
        printTitle("读者菜单 —— " + reader->getName() + "（" + reader->getType() + "）");
        reader->showInfo(cout);
        cout << "\n   1. 浏览全部资源        2. 按关键字搜索\n"
             << "   3. 借阅资源            4. 归还资源\n"
             << "   5. 我的借阅记录        6. 修改密码\n"
             << "   0. 注销\n";

        const int choice = readInt("请选择：", 0, 6);
        if (choice == 0)
            return;

        switch (choice)
        {
        case 1:
            library.showAllResources();
            break;
        case 2:
        {
            const string keyword = askNonEmpty("请输入编号 / 书名 / ISBN 中的关键字：");
            const std::vector<Resource*> result = library.searchResources(keyword);
            cout << "\n共找到 " << result.size() << " 条结果：\n";
            for (const Resource* resource : result)
            {
                cout << *resource;
                cout << "\n";
            }
            break;
        }
        case 3:
        {
            const string id = askNonEmpty("请输入要借阅的资源编号：");
            string message;
            if (library.borrowResource(reader->getId(), id, message))
            {
                cout << "\n" << message << "\n";
                library.saveAll();
            }
            else
            {
                cout << "\n借阅失败：" << message << "\n";
            }
            break;
        }
        case 4:
        {
            const string id = askNonEmpty("请输入要归还的资源编号：");
            string message;
            if (library.returnResource(reader->getId(), id, message))
            {
                cout << "\n" << message << "\n";
                library.saveAll();
            }
            else
            {
                cout << "\n归还失败：" << message << "\n";
            }
            break;
        }
        case 5:
            library.showRecordsOfReader(reader->getId());
            break;
        case 6:
        {
            const string oldPassword = askNonEmpty("请输入原密码：");
            if (!reader->checkPassword(oldPassword))
            {
                cout << "  原密码不正确，修改失败。\n";
                break;
            }
            const string newPassword = askNonEmpty("请输入新密码：");
            reader->setPassword(newPassword);
            library.saveAll();
            cout << "  密码修改成功！\n";
            break;
        }
        default:
            break;
        }
        pauseScreen();
    }
}

void readerLogin(Library& library)
{
    printTitle("读者登录");
    const string id = askNonEmpty("学号 / 工号：");
    const string password = askNonEmpty("密码：");

    Reader* reader = library.login(id, password);
    if (reader == nullptr)
    {
        cout << "\n登录失败：账号不存在或密码不正确。\n";
        return;
    }

    cout << "\n登录成功，欢迎 " << reader->getName() << "！\n";
    readerMenu(library, reader);
}

void registerReader(Library& library)
{
    printTitle("读者注册（默认注册为学生）");
    const string id = askNonEmpty("学号：");
    if (library.findReader(id) != nullptr)
    {
        cout << "  该学号已经注册过了。\n";
        return;
    }

    const string name = askNonEmpty("姓名：");
    const string dept = askNonEmpty("院系：");
    const string major = askNonEmpty("专业：");
    const string password = askNonEmpty("设置密码：");

    Student* student = new Student(id, name, dept, password, 5, major);
    if (library.addReader(student))
    {
        library.saveAll();
        cout << "\n注册成功！现在可以用学号和密码登录了。\n";
    }
    else
    {
        delete student;
        cout << "\n注册失败，请稍后再试。\n";
    }
}
} // namespace

int main()
{
    Library library("星辰图书馆", "data");

    // 第一次运行时没有 data 目录，自动生成示例数据
    if (!library.loadAll())
    {
        cout << "没有找到数据文件，正在创建示例数据...\n";
        library.seedDemoData();
        library.saveAll();
        cout << "示例数据创建完成。\n";
        cout << "管理员账号：admin    密码：admin123\n";
        cout << "读者账号示例：20230001 / 123456，T0001 / 123456\n";
        pauseScreen();
    }

    while (true)
    {
        printTitle("图书馆借阅管理系统");
        cout << "   1. 管理员登录\n"
             << "   2. 读者登录\n"
             << "   3. 读者注册\n"
             << "   0. 保存并退出\n";

        const int choice = readInt("请选择：", 0, 3);
        if (choice == 0)
            break;

        switch (choice)
        {
        case 1: adminLogin(library); break;
        case 2: readerLogin(library); break;
        case 3: registerReader(library); break;
        default: break;
        }
    }

    if (library.saveAll())
        cout << "\n数据已保存到 data 目录，下次启动会自动读取。\n";
    cout << "\n感谢使用，再见！\n";
    return 0;
}

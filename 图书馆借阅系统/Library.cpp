#include "Library.h"

#include "Resource.h"
#include "Book.h"
#include "Magazine.h"
#include "EResource.h"
#include "Reader.h"
#include "Student.h"
#include "Teacher.h"
#include "TextUtil.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

Library::Library(const std::string& name, const std::string& dataDir)
    : name(name), dataDir(dataDir)
{
}

Library::~Library()
{
    clearAll();
}

void Library::clearAll()
{
    // Resource 和 Reader 的析构函数都是虚函数，
    // 所以这里 delete 基类指针也能正确释放子类对象
    for (Resource* resource : resources)
        delete resource;
    resources.clear();

    for (Reader* reader : readers)
        delete reader;
    readers.clear();

    records.clear();
}

// ============================================================
//  资源管理
// ============================================================

bool Library::addResource(Resource* resource)
{
    if (resource == nullptr)
        return false;
    if (findResource(resource->getId()) != nullptr)
        return false;

    resources.push_back(resource);   // 所有权交给 Library，析构时统一 delete
    return true;
}

Resource* Library::findResource(const std::string& id) const
{
    for (Resource* resource : resources)
    {
        if (resource->getId() == id)
            return resource;
    }
    return nullptr;
}

std::vector<Resource*> Library::searchResources(const std::string& keyword) const
{
    std::vector<Resource*> result;
    for (Resource* resource : resources)
    {
        // 编号、名称、ISBN（或链接）里任意一个包含关键字就算命中
        if (containsText(resource->getId(), keyword) ||
            containsText(resource->getName(), keyword) ||
            containsText(resource->getCode(), keyword))
        {
            result.push_back(resource);
        }
    }
    return result;
}

bool Library::removeResource(const std::string& id, std::string& message)
{
    Resource* resource = findResource(id);
    if (resource == nullptr)
    {
        message = "没有找到编号为 " + id + " 的资源。";
        return false;
    }

    // 还有没还回来的书，不能直接从馆藏里删掉
    for (const BorrowRecord& record : records)
    {
        if (record.getResourceId() == id && !record.isReturned())
        {
            message = "该资源还有 " + record.getReaderName() + " 没有归还，暂时不能删除。";
            return false;
        }
    }

    resources.erase(std::remove(resources.begin(), resources.end(), resource), resources.end());
    delete resource;
    message = "已删除资源，编号 " + id + "。";
    return true;
}

void Library::showAllResources() const
{
    std::cout << "\n当前馆藏资源共 " << resources.size() << " 种：\n\n";
    if (resources.empty())
    {
        std::cout << "  （暂无资源，请先添加）\n";
        return;
    }

    int index = 1;
    for (const Resource* resource : resources)
    {
        std::cout << "  <" << index++ << "> ";
        // 这里 *resource 是基类引用，operator<< 内部调用虚函数 showInfo，
        // 实际输出的是 Book / Magazine / EResource 各自的格式
        std::cout << *resource;
        std::cout << "\n";
    }
}

// ============================================================
//  借阅人管理
// ============================================================

bool Library::addReader(Reader* reader)
{
    if (reader == nullptr)
        return false;
    if (findReader(reader->getId()) != nullptr)
        return false;

    readers.push_back(reader);
    return true;
}

Reader* Library::findReader(const std::string& id) const
{
    for (Reader* reader : readers)
    {
        if (reader->getId() == id)
            return reader;
    }
    return nullptr;
}

bool Library::removeReader(const std::string& id, std::string& message)
{
    Reader* reader = findReader(id);
    if (reader == nullptr)
    {
        message = "没有找到编号为 " + id + " 的借阅人。";
        return false;
    }

    if (reader->getBorrowed() > 0)
    {
        message = "该借阅人还有 " + std::to_string(reader->getBorrowed()) + " 本没归还，暂时不能删除。";
        return false;
    }

    readers.erase(std::remove(readers.begin(), readers.end(), reader), readers.end());
    delete reader;
    message = "已删除借阅人 " + id + "。";
    return true;
}

Reader* Library::login(const std::string& id, const std::string& password) const
{
    Reader* reader = findReader(id);
    if (reader != nullptr && reader->checkPassword(password))
        return reader;
    return nullptr;
}

void Library::showAllReaders() const
{
    std::cout << "\n当前借阅人共 " << readers.size() << " 人：\n\n";
    if (readers.empty())
    {
        std::cout << "  （暂无借阅人）\n";
        return;
    }

    int index = 1;
    for (const Reader* reader : readers)
    {
        std::cout << "  <" << index++ << "> ";
        reader->showInfo(std::cout);
        std::cout << "\n";
    }
}

// ============================================================
//  借阅 / 归还
// ============================================================

bool Library::hasActiveRecord(const std::string& readerId, const std::string& resourceId) const
{
    for (const BorrowRecord& record : records)
    {
        if (record.getReaderId() == readerId &&
            record.getResourceId() == resourceId &&
            !record.isReturned())
        {
            return true;
        }
    }
    return false;
}

bool Library::borrowResource(const std::string& readerId, const std::string& resourceId,
                             std::string& message)
{
    Reader* reader = findReader(readerId);
    if (reader == nullptr)
    {
        message = "借阅人不存在，请先确认学号/工号。";
        return false;
    }

    Resource* resource = findResource(resourceId);
    if (resource == nullptr)
    {
        message = "资源不存在，请先确认资源编号。";
        return false;
    }

    if (!resource->isAvailable())
    {
        message = "《" + resource->getName() + "》已经全部借出，等有人归还后再来吧。";
        return false;
    }

    if (!reader->canBorrow())
    {
        message = reader->getName() + " 已经借了 " + std::to_string(reader->getBorrowed()) +
                  " 本，达到了上限（" + std::to_string(reader->getMaxBorrow()) + " 本）。";
        return false;
    }

    if (hasActiveRecord(readerId, resourceId))
    {
        message = "同一个人不能同时借两份相同的资源，请先归还。";
        return false;
    }

    const Date today = Date::today();
    const Date due = today + reader->getBorrowDays();   // 借期由借阅人类型决定

    resource->borrowOne();      // 资源可借数 -1
    reader->borrowOne();        // 本人已借数 +1
    records.emplace_back(readerId, reader->getName(), resourceId, resource->getName(), today, due);

    message = "借阅成功！《" + resource->getName() + "》应于 " + due.toString() + " 之前归还。";
    return true;
}

bool Library::returnResource(const std::string& readerId, const std::string& resourceId,
                             std::string& message)
{
    Reader* reader = findReader(readerId);
    Resource* resource = findResource(resourceId);
    if (reader == nullptr || resource == nullptr)
    {
        message = "借阅人或资源不存在，请检查编号。";
        return false;
    }

    // 找到这条还没归还的记录
    BorrowRecord* target = nullptr;
    for (BorrowRecord& record : records)
    {
        if (record.getReaderId() == readerId &&
            record.getResourceId() == resourceId &&
            !record.isReturned())
        {
            target = &record;
            break;
        }
    }

    if (target == nullptr)
    {
        message = "没有找到这条未归还的借阅记录。";
        return false;
    }

    const Date today = Date::today();
    const int overdue = target->overdueDays(today);
    const double fine = overdue * reader->getFinePerDay();   // 逾期罚款 = 天数 × 每天罚金

    target->markReturned(today, fine);
    resource->giveBackOne();
    reader->giveBackOne();

    if (overdue > 0)
    {
        message = "归还成功。已逾期 " + std::to_string(overdue) + " 天，需缴罚款 " + money(fine) + " 元。";
    }
    else
    {
        message = "归还成功，感谢按时归还！";
    }
    return true;
}

void Library::printRecord(const BorrowRecord& record, const Date& today) const
{
    std::cout << record.getReaderName() << "（" << record.getReaderId() << "）"
              << " 借《" << record.getResourceName() << "》[" << record.getResourceId() << "]\n"
              << "      借出日期：" << record.getBorrowDate().toString()
              << "    应还日期：" << record.getDueDate().toString()
              << "    状态：" << record.statusText(today) << "\n";
}

void Library::showRecordsOfReader(const std::string& readerId) const
{
    const Date today = Date::today();
    int count = 0;

    std::cout << "\n借阅人 " << readerId << " 的借阅记录：\n\n";
    for (const BorrowRecord& record : records)
    {
        if (record.getReaderId() != readerId)
            continue;
        std::cout << "  ";
        printRecord(record, today);
        std::cout << "\n";
        ++count;
    }

    if (count == 0)
        std::cout << "  （还没有借过书）\n";
}

void Library::showAllRecords() const
{
    const Date today = Date::today();
    std::cout << "\n全部借阅记录共 " << records.size() << " 条：\n\n";
    if (records.empty())
    {
        std::cout << "  （暂无借阅记录）\n";
        return;
    }

    int index = 1;
    for (const BorrowRecord& record : records)
    {
        std::cout << "  <" << index++ << "> ";
        printRecord(record, today);
        std::cout << "\n";
    }
}

void Library::showOverdue() const
{
    const Date today = Date::today();
    std::cout << "\n当前逾期未还的记录：\n\n";

    int count = 0;
    double totalFine = 0.0;
    for (const BorrowRecord& record : records)
    {
        if (record.isReturned())
            continue;

        const int days = record.overdueDays(today);
        if (days <= 0)
            continue;

        const Reader* reader = findReader(record.getReaderId());
        const double perDay = (reader != nullptr) ? reader->getFinePerDay() : 0.0;
        const double fine = days * perDay;
        totalFine += fine;

        std::cout << "  " << record.getReaderName() << "（" << record.getReaderId() << "）"
                  << " 借《" << record.getResourceName() << "》\n"
                  << "      应还 " << record.getDueDate().toString()
                  << "，已逾期 " << days << " 天，预计罚款 " << money(fine) << " 元\n\n";
        ++count;
    }

    if (count == 0)
    {
        std::cout << "  （没有逾期记录，大家都很守约）\n";
    }
    else
    {
        std::cout << "  共 " << count << " 条逾期，预计罚款合计 " << money(totalFine) << " 元。\n";
    }
}

void Library::showStatistics() const
{
    int totalCopies = 0;
    int availCopies = 0;
    for (const Resource* resource : resources)
    {
        totalCopies += resource->getTotalNum();
        availCopies += resource->getAvailNum();
    }

    const Date today = Date::today();
    int activeLoans = 0;
    int overdueLoans = 0;
    double fineSum = 0.0;
    for (const BorrowRecord& record : records)
    {
        fineSum += record.getFine();
        if (!record.isReturned())
        {
            ++activeLoans;
            if (record.overdueDays(today) > 0)
                ++overdueLoans;
        }
    }

    std::cout << "\n图书馆数据统计：\n\n"
              << "  资源种类：" << resources.size() << " 种\n"
              << "  馆藏总量：" << totalCopies << " 份，其中可借 " << availCopies << " 份\n"
              << "  借阅人数：" << readers.size() << " 人\n"
              << "  借阅记录：" << records.size() << " 条，其中在借 " << activeLoans << " 条\n"
              << "  逾期未还：" << overdueLoans << " 条\n"
              << "  累计罚款：" << money(fineSum) << " 元\n";
}

// ============================================================
//  文件存取（实验六：输入输出流）
// ============================================================

std::string Library::fileName(const std::string& base) const
{
    return dataDir + "/" + base;
}

bool Library::saveAll() const
{
    std::error_code error;
    std::filesystem::create_directories(dataDir, error);

    // 1. 保存全部资源：每个对象一行，内容由子类的 serialize() 决定（多态）
    {
        std::ofstream out(fileName("resources.txt"));
        if (!out)
            return false;
        for (const Resource* resource : resources)
            out << resource->serialize() << "\n";
    }

    // 2. 保存全部借阅人
    {
        std::ofstream out(fileName("readers.txt"));
        if (!out)
            return false;
        for (const Reader* reader : readers)
            out << reader->serialize() << "\n";
    }

    // 3. 保存全部借阅记录
    {
        std::ofstream out(fileName("records.txt"));
        if (!out)
            return false;
        for (const BorrowRecord& record : records)
            out << record.serialize() << "\n";
    }

    return true;
}

bool Library::loadAll()
{
    bool loadedAny = false;
    std::string line;

    // 1. 读资源：交给 Resource 的工厂函数，根据类型创建对应的子类对象
    {
        std::ifstream in(fileName("resources.txt"));
        if (in)
        {
            loadedAny = true;
            clearAll();
            while (std::getline(in, line))
            {
                line = trim(line);
                if (line.empty())
                    continue;

                Resource* resource = Resource::createFromLine(line);
                if (resource == nullptr)
                    continue;

                if (findResource(resource->getId()) != nullptr)
                    delete resource;            // 编号重复，丢弃
                else
                    resources.push_back(resource);
            }
        }
    }

    // 2. 读借阅人
    {
        std::ifstream in(fileName("readers.txt"));
        if (in)
        {
            loadedAny = true;
            while (std::getline(in, line))
            {
                line = trim(line);
                if (line.empty())
                    continue;

                Reader* reader = Reader::createFromLine(line);
                if (reader == nullptr)
                    continue;

                if (findReader(reader->getId()) != nullptr)
                    delete reader;
                else
                    readers.push_back(reader);
            }
        }
    }

    // 3. 读借阅记录
    {
        std::ifstream in(fileName("records.txt"));
        if (in)
        {
            loadedAny = true;
            while (std::getline(in, line))
            {
                BorrowRecord record;
                if (BorrowRecord::parse(trim(line), record))
                    records.push_back(record);
            }
        }
    }

    return loadedAny;
}

// 第一次运行时没有数据文件，这里生成一批示例数据，方便直接演示
void Library::seedDemoData()
{
    addResource(new Book("B001", "C++程序设计（第4版）", "9787302590625", 5,
                         "郑莉", "清华大学出版社", 59.80, 420));
    addResource(new Book("B002", "算法导论（原书第3版）", "9787111407010", 3,
                         "Thomas H. Cormen", "机械工业出版社", 128.00, 780));
    addResource(new Book("B003", "活着", "9787506365437", 4,
                         "余华", "作家出版社", 45.00, 191));
    addResource(new Magazine("M001", "读者（2026年第20期）", "CN62-1118/Z", 3,
                             "2026-10", "甘肃人民出版社"));
    addResource(new EResource("E001", "C++ Primer 中文版（电子版）",
                              "https://library.example.com/ebook/cpp-primer", 10,
                              "2028-12", "PDF"));

    addReader(new Student("20230001", "张小明", "计算机学院", "123456", 5, "软件工程"));
    addReader(new Student("20230002", "李小红", "外国语学院", "123456", 5, "英语"));
    addReader(new Teacher("T0001", "王老师", "数学学院", "123456", 10, "副教授"));

    // 造一条“已经逾期”的借阅记录，方便演示逾期罚款功能
    const Date today = Date::today();
    const Date borrowDay = today + (-40);
    const Date dueDay = today + (-10);

    Resource* resource = findResource("B002");
    Reader* reader = findReader("20230001");
    if (resource != nullptr && reader != nullptr)
    {
        resource->borrowOne();
        reader->borrowOne();
        records.emplace_back(reader->getId(), reader->getName(),
                             resource->getId(), resource->getName(),
                             borrowDay, dueDay);
    }
}

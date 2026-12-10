#pragma once
#include <string>
#include <vector>

#include "Date.h"
#include "BorrowRecord.h"

class Resource;   // 前向声明，具体的头文件在 Library.cpp 里再包含
class Reader;

/*
 * Library.h —— 图书馆类（实验二：组合关系）
 *
 * 图书馆“拥有”一批资源、一批借阅人和一批借阅记录，
 * 这是典型的组合关系（has-a）：
 *     Library  ──包含──>  vector<Resource*>   资源表
 *     Library  ──包含──>  vector<Reader*>     借阅人表
 *     Library  ──包含──>  vector<BorrowRecord> 借阅记录表
 *
 * 【实验四·多态】资源表里存的是基类指针 Resource*，指向 Book / Magazine / EResource
 * 各自的真实对象；遍历时通过基类指针调用 showInfo()，会自动执行对应子类的版本。
 * 【实验五·vector】用 vector 代替固定大小数组，增加、删除都很方便。
 * 【实验六·文件流】saveAll / loadAll 把三张表存进文本文件，程序重开还能接着用。
 */
class Library
{
public:
    explicit Library(const std::string& name = "星辰图书馆",
                     const std::string& dataDir = "data");
    ~Library();

    // 内部用 new 出来的指针管理对象，禁止拷贝，避免两个 Library 重复 delete
    Library(const Library&) = delete;
    Library& operator=(const Library&) = delete;

    const std::string& getName() const { return name; }
    size_t resourceCount() const { return resources.size(); }
    size_t readerCount() const { return readers.size(); }
    size_t recordCount() const { return records.size(); }

    // ================= 资源管理 =================
    // 添加资源：成功时由图书馆接管指针的所有权；失败（编号重复）时由调用者负责 delete
    bool addResource(Resource* resource);
    Resource* findResource(const std::string& id) const;
    std::vector<Resource*> searchResources(const std::string& keyword) const;
    bool removeResource(const std::string& id, std::string& message);
    void showAllResources() const;

    // ================= 借阅人管理 =================
    bool addReader(Reader* reader);
    Reader* findReader(const std::string& id) const;
    bool removeReader(const std::string& id, std::string& message);
    Reader* login(const std::string& id, const std::string& password) const;
    void showAllReaders() const;

    // ================= 借阅 / 归还 =================
    bool borrowResource(const std::string& readerId, const std::string& resourceId,
                        std::string& message);
    bool returnResource(const std::string& readerId, const std::string& resourceId,
                        std::string& message);
    void showRecordsOfReader(const std::string& readerId) const;
    void showAllRecords() const;
    void showOverdue() const;
    void showStatistics() const;

    // ================= 文件存取（实验六）=================
    bool saveAll() const;
    bool loadAll();
    void seedDemoData();                 // 第一次运行时写入一批示例数据

private:
    std::string fileName(const std::string& base) const;   // 拼出 data\xxx.txt
    void clearAll();                                        // 释放全部 new 出来的对象
    bool hasActiveRecord(const std::string& readerId,
                         const std::string& resourceId) const;
    void printRecord(const BorrowRecord& record, const Date& today) const;

    std::string name;                        // 图书馆名称
    std::string dataDir;                     // 数据文件所在目录
    std::vector<Resource*> resources;        // 全部资源（基类指针，体现多态）
    std::vector<Reader*> readers;            // 全部借阅人（基类指针，体现多态）
    std::vector<BorrowRecord> records;       // 全部借阅记录（普通对象）
};

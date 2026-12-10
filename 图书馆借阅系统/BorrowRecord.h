#pragma once
#include <string>
#include "Date.h"

/*
 * BorrowRecord.h —— 一条借阅记录
 *
 * 记录“谁、在什么时候、借了哪份资源、应该什么时候还、实际什么时候还、罚了多少钱”。
 * 借阅记录本身用普通对象保存（放进 vector<BorrowRecord>），
 * 它只是数据，不需要多态，所以不用继承。
 */
class BorrowRecord
{
public:
    BorrowRecord();
    BorrowRecord(const std::string& readerId, const std::string& readerName,
                 const std::string& resourceId, const std::string& resourceName,
                 const Date& borrowDate, const Date& dueDate);

    const std::string& getReaderId() const { return readerId; }
    const std::string& getReaderName() const { return readerName; }
    const std::string& getResourceId() const { return resourceId; }
    const std::string& getResourceName() const { return resourceName; }
    const Date& getBorrowDate() const { return borrowDate; }
    const Date& getDueDate() const { return dueDate; }
    const Date& getReturnDate() const { return returnDate; }
    bool isReturned() const { return returned; }
    double getFine() const { return fine; }

    // 归还时调用：记录归还日期和罚款
    void markReturned(const Date& date, double fineAmount);

    // 以某一天为基准，计算已经逾期多少天（没逾期返回 0）
    int overdueDays(const Date& base) const;

    // 状态文字：已归还 / 未还（正常） / 未还（逾期 n 天）
    std::string statusText(const Date& today) const;

    // ---- 文件存取（实验六）----
    std::string serialize() const;
    static bool parse(const std::string& line, BorrowRecord& record);

    static constexpr char SEP = '|';

private:
    std::string readerId;       // 借阅人编号
    std::string readerName;     // 借阅人姓名（冗余保存，方便显示）
    std::string resourceId;     // 资源编号
    std::string resourceName;   // 资源名称（冗余保存，方便显示）
    Date borrowDate;            // 借出日期
    Date dueDate;               // 应还日期
    Date returnDate;            // 实际归还日期（未归还时无意义）
    bool returned;              // 是否已归还
    double fine;                // 罚款金额
};

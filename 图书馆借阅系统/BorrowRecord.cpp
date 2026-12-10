#include "BorrowRecord.h"
#include "TextUtil.h"

#include <sstream>
#include <vector>

BorrowRecord::BorrowRecord()
    : readerId(""), readerName(""), resourceId(""), resourceName(""),
      borrowDate(), dueDate(), returnDate(), returned(false), fine(0.0)
{
}

BorrowRecord::BorrowRecord(const std::string& readerId, const std::string& readerName,
                           const std::string& resourceId, const std::string& resourceName,
                           const Date& borrowDate, const Date& dueDate)
    : readerId(readerId), readerName(readerName),
      resourceId(resourceId), resourceName(resourceName),
      borrowDate(borrowDate), dueDate(dueDate),
      returnDate(), returned(false), fine(0.0)
{
}

void BorrowRecord::markReturned(const Date& date, double fineAmount)
{
    returned = true;
    returnDate = date;
    fine = (fineAmount > 0.0) ? fineAmount : 0.0;
}

int BorrowRecord::overdueDays(const Date& base) const
{
    // 已归还的，按实际归还日期算；未归还的，按传入的“今天”算
    const Date endDate = returned ? returnDate : base;
    const int days = endDate - dueDate;
    return days > 0 ? days : 0;
}

std::string BorrowRecord::statusText(const Date& today) const
{
    if (returned)
    {
        std::ostringstream oss;
        oss << "已归还（" << returnDate.toString() << "）";
        if (fine > 0.0)
            oss << "，罚款 " << money(fine) << " 元";
        return oss.str();
    }

    const int days = overdueDays(today);
    if (days > 0)
        return "未归还，已逾期 " + std::to_string(days) + " 天";
    return "未归还，在借期内";
}

// 保存格式：借阅人编号|借阅人姓名|资源编号|资源名称|借出日期|应还日期|是否已还|归还日期|罚款
std::string BorrowRecord::serialize() const
{
    std::ostringstream oss;
    oss << readerId << SEP << readerName << SEP << resourceId << SEP << resourceName << SEP
        << borrowDate.toString() << SEP << dueDate.toString() << SEP
        << (returned ? 1 : 0) << SEP
        << (returned ? returnDate.toString() : std::string("-")) << SEP
        << money(fine);
    return oss.str();
}

bool BorrowRecord::parse(const std::string& line, BorrowRecord& record)
{
    const std::vector<std::string> fields = splitLine(line);
    if (fields.size() < 9)
        return false;

    record.readerId = trim(fields[0]);
    record.readerName = trim(fields[1]);
    record.resourceId = trim(fields[2]);
    record.resourceName = trim(fields[3]);
    record.borrowDate = Date(trim(fields[4]));
    record.dueDate = Date(trim(fields[5]));
    record.returned = (trim(fields[6]) == "1");
    record.returnDate = record.returned ? Date(trim(fields[7])) : Date();
    record.fine = toDouble(fields[8], 0.0);

    return record.borrowDate.isValid() && record.dueDate.isValid();
}

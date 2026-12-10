#pragma once
#include <string>
#include <iostream>

/*
 * Resource.h —— 图书资源基类（实验四：多态；实验六：增加文件存取接口）
 */
class Resource
{
public:
    Resource();
    Resource(const std::string& id, const std::string& name,
             const std::string& code, int totalNum);
    virtual ~Resource();

    const std::string& getId() const { return id; }
    const std::string& getName() const { return name; }
    const std::string& getCode() const { return code; }
    int getTotalNum() const { return totalNum; }
    int getAvailNum() const { return availNum; }

    void setName(const std::string& value) { name = value; }
    void setCode(const std::string& value) { code = value; }
    bool setTotalNum(int num);

    void addCount(int num);
    bool reduceCount(int num);
    bool borrowOne();
    bool giveBackOne();
    bool isAvailable() const { return availNum > 0; }

    virtual std::string getType() const = 0;
    virtual void showInfo(std::ostream& os) const = 0;
    virtual int getBorrowDays() const = 0;

    // 实验六：把对象转成一行文本，供文件保存
    virtual std::string serialize() const = 0;
    // 实验六：按类型字段创建对应的子类对象
    static Resource* createFromLine(const std::string& line);

    static constexpr char SEP = '|';

protected:
    std::string id;
    std::string name;
    std::string code;
    int totalNum;
    int availNum;
};

std::ostream& operator<<(std::ostream& os, const Resource& resource);

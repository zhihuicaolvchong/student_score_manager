// ============================================================
// Person.cpp —— 人员类继承体系的实现
// ============================================================
#include "core/Person.h"

namespace ssm {

// ---------------------------- Person ----------------------------
Person::Person(const std::string& id, const std::string& name,
               const std::string& gender, const std::string& phone)
    : _id(id), _name(name), _gender(gender), _phone(phone)
{
}

Person::~Person() = default;   // 虚析构函数：即使派生类用默认析构，也要在基类声明为 virtual

void Person::print(std::ostream& os) const
{
    // 基类只负责输出公共的四个字段，具体角色信息由派生类补充
    os << "账号: " << _id
       << "  姓名: " << _name
       << "  性别: " << _gender
       << "  联系方式: " << _phone;
}

bool Person::operator==(const Person& other) const
{
    return _id == other._id;      // 账号（学号/工号）在系统内唯一
}

bool Person::operator<(const Person& other) const
{
    return _id < other._id;       // 按账号字典序比较，std::sort 可用
}

std::ostream& operator<<(std::ostream& os, const Person& person)
{
    // 调用虚函数 print：传入的是派生类对象时，实际执行派生类的版本（动态绑定）
    person.print(os);
    return os;
}

// ---------------------------- Student ----------------------------
Student::Student(const std::string& id, const std::string& name,
                 const std::string& gender, int grade,
                 const std::string& className, const std::string& phone)
    : Person(id, name, gender, phone),   // 用基类名在初始化列表中调用基类构造函数
      _grade(grade), _className(className)
{
}

void Student::print(std::ostream& os) const
{
    Person::print(os);                   // 先输出基类部分
    os << "  年级: " << _grade
       << "  班级: " << _className
       << "  身份: 学生";
}

// ---------------------------- Teacher ----------------------------
Teacher::Teacher(const std::string& id, const std::string& name,
                 const std::string& gender, const std::string& phone)
    : Person(id, name, gender, phone)
{
}

void Teacher::print(std::ostream& os) const
{
    Person::print(os);
    os << "  身份: 教师  所辖班级: ";
    if (_classes.empty()) {
        os << "（未分配）";
    }
    for (std::size_t i = 0; i < _classes.size(); ++i) {
        os << (i == 0 ? "" : "、") << _classes[i];
    }
}

void Teacher::addClass(const std::string& className)
{
    if (!manages(className)) {
        _classes.push_back(className);
    }
}

bool Teacher::manages(const std::string& className) const
{
    for (const std::string& item : _classes) {
        if (item == className) {
            return true;
        }
    }
    return false;
}

// ---------------------------- Admin ----------------------------
Admin::Admin(const std::string& id, const std::string& name,
             const std::string& gender, const std::string& phone)
    : Person(id, name, gender, phone)
{
}

void Admin::print(std::ostream& os) const
{
    Person::print(os);
    os << "  身份: 超级管理员";
}

} // namespace ssm
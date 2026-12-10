// ============================================================
// Person.h —— 人员类继承体系（Person / Student / Teacher / Admin）
// 对应教材：第3章 类与对象、第6章 继承、第7章 虚函数和多态
// 设计要点：Person 是抽象类（含纯虚函数 roleName），派生类重写后通过基类指针访问，
//          实现“用同一套接口处理三种不同角色”的多态效果
// ============================================================
#ifndef PERSON_H
#define PERSON_H

#include <string>
#include <vector>
#include <iostream>

namespace ssm {

// ---------------------------- 抽象基类 Person ----------------------------
class Person
{
public:
    Person() = default;
    Person(const std::string& id,
           const std::string& name,
           const std::string& gender,
           const std::string& phone);

    // 虚析构函数：用基类指针 delete 派生类对象时，必须保证派生类析构函数被调用（第7章）
    virtual ~Person();

    // 纯虚函数：使 Person 成为抽象类，不能直接创建对象
    virtual std::string roleName() const = 0;

    // 输出本人信息：派生类通过重写扩展内容，operator<< 调用此函数即产生多态输出
    virtual void print(std::ostream& os) const;

    // ---- 运算符重载（第4章）----
    bool operator==(const Person& other) const;   // 学号相同即认为是同一个人
    bool operator<(const Person& other) const;    // 按学号排序，便于 std::sort
    Person& operator=(const Person& other) = default;

    // 友元函数：允许直接访问 _id / _name 等私有成员
    friend std::ostream& operator<<(std::ostream& os, const Person& person);

    // ---- 属性访问器 ----
    const std::string& id() const { return _id; }
    const std::string& name() const { return _name; }
    const std::string& gender() const { return _gender; }
    const std::string& phone() const { return _phone; }

    void setId(const std::string& id) { _id = id; }
    void setName(const std::string& name) { _name = name; }
    void setGender(const std::string& gender) { _gender = gender; }
    void setPhone(const std::string& phone) { _phone = phone; }

protected:
    std::string _id;      // 学号 / 工号 / 管理员账号
    std::string _name;    // 姓名
    std::string _gender;  // 性别
    std::string _phone;   // 联系方式
};

// ---------------------------- 学生类 ----------------------------
class Student : public Person
{
public:
    Student() = default;
    Student(const std::string& id, const std::string& name,
            const std::string& gender, int grade,
            const std::string& className, const std::string& phone);

    std::string roleName() const override { return "学生"; }
    void print(std::ostream& os) const override;

    int grade() const { return _grade; }
    const std::string& className() const { return _className; }

    void setGrade(int grade) { _grade = grade; }
    void setClassName(const std::string& className) { _className = className; }

private:
    int _grade = 0;                 // 年级，例如 2025
    std::string _className;         // 班级，例如 计科2501
};

// ---------------------------- 教师类（班主任） ----------------------------
class Teacher : public Person
{
public:
    Teacher() = default;
    Teacher(const std::string& id, const std::string& name,
            const std::string& gender, const std::string& phone);

    std::string roleName() const override { return "教师"; }
    void print(std::ostream& os) const override;

    // 一个教师可以管理多个班级（组合关系：教师“拥有”班级名字符串集合）
    const std::vector<std::string>& classes() const { return _classes; }
    void setClasses(const std::vector<std::string>& classes) { _classes = classes; }
    void addClass(const std::string& className);
    bool manages(const std::string& className) const;

private:
    std::vector<std::string> _classes;   // 所辖班级列表
};

// ---------------------------- 超级管理员类 ----------------------------
class Admin : public Person
{
public:
    Admin() = default;
    Admin(const std::string& id, const std::string& name,
          const std::string& gender, const std::string& phone);

    std::string roleName() const override { return "超级管理员"; }
    void print(std::ostream& os) const override;
};

} // namespace ssm

#endif // PERSON_H
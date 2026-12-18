// Person.h —— 人员类继承体系（Person / Student / Teacher / Admin）

// 设计要点：Person 是抽象类（含纯虚函数 roleName），派生类重写后通过基类指针访问，

//          实现“用同一套接口处理三种不同角色”的多态效果

// 说明：本头文件只放类声明，成员函数实现见 Person.cpp

#ifndef PERSON_H

#define PERSON_H

#include <string>

#include <vector>

#include <iostream>

using namespace std;

// 抽象基类 Person

class Person

{

public:

    // 构造函数：初始化公共成员（账号、姓名、性别、电话）
    Person();

    // 构造函数：初始化公共成员（账号、姓名、性别、电话）
    Person(const string& id,

           const string& name,

           const string& gender,

           const string& phone);

    // 虚析构函数：用基类指针 delete 派生类对象时，必须保证派生类析构函数被调用

    virtual ~Person();

    // 纯虚函数：使 Person 成为抽象类，不能直接创建对象

    virtual string roleName() const = 0;

    // 输出本人信息：派生类通过重写扩展内容，operator<< 调用此函数即产生多态输出

    virtual void print(ostream& os) const;

    // 运算符重载

    bool operator==(const Person& other) const;   // 学号相同即认为是同一个人

    bool operator<(const Person& other) const;    // 按学号排序，便于 sort

    Person& operator=(const Person& other);

    // 友元函数：允许直接访问 _id / _name 等私有成员

    friend ostream& operator<<(ostream& os, const Person& person);

    // 人员公共信息：学号、姓名、性别、联系方式的读取与设置

    const string& id() const;

    const string& name() const;

    const string& gender() const;

    const string& phone() const;

    void setId(const string& id);

    void setName(const string& name);

    void setGender(const string& gender);

    void setPhone(const string& phone);

protected:

    string _id;      // 学号 / 工号 / 管理员账号

    string _name;    // 姓名

    string _gender;  // 性别

    string _phone;   // 联系方式

};

// 学生类

class Student : public Person

{

public:

    Student();

    Student(const string& id, const string& name,

            const string& gender, int grade,

            const string& className, const string& phone);

    // 返回当前角色的中文身份
    string roleName() const;

    // 输出学生的年级、班级等信息
    void print(ostream& os) const;

    // 学生年级、班级的读取与设置

    int grade() const;

    const string& className() const;

    void setGrade(int grade);

    void setClassName(const string& className);

private:

    int _grade = 0;                 // 年级，例如 2025

    string _className;         // 班级，例如 专业0001

};

// 教师类（班主任）

class Teacher : public Person

{

public:

    Teacher();

    Teacher(const string& id, const string& name,

            const string& gender, const string& phone);

    // 返回当前角色的中文身份
    string roleName() const;

    // 输出教师身份及其所辖班级
    void print(ostream& os) const;

    // 教师所辖班级的读取、添加与归属判断

    const vector<string>& classes() const;

    void setClasses(const vector<string>& classes);

    void addClass(const string& className);

    bool manages(const string& className) const;

private:

    vector<string> _classes;   // 所辖班级列表

};

// 超级管理员类

class Admin : public Person

{

public:

    Admin();

    Admin(const string& id, const string& name,

          const string& gender, const string& phone);

    // 返回当前角色的中文身份
    string roleName() const;

    // 输出管理员身份信息
    void print(ostream& os) const;

};

#endif // PERSON_H

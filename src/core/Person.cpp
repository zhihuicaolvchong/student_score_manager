// 人员类继承体系

#include "core/Person.h"

using namespace std;

// Person

Person::Person() {}

// 构造函数：初始化公共成员（账号、姓名、性别、电话）
Person::Person(const string& id, const string& name,  //构造函数与成员初始化列表，进入函数体前初始化账号、姓名等公共字段

               const string& gender, const string& phone)

    : _id(id), _name(name), _gender(gender), _phone(phone)  //初始化列表，按声明顺序初始化受保护成员

{

}

Person::~Person() {}   // 虚析构函数：即使派生类用默认析构，也要在基类声明为 virtual

// 输出人员公共信息，派生类可重写补充角色内容
void Person::print(ostream& os) const

{

    // 基类只负责输出公共的四个字段，具体角色信息由派生类补充

    os << "账号: " << _id

       << "  姓名: " << _name

       << "  性别: " << _gender

       << "  联系方式: " << _phone;

}

bool Person::operator==(const Person& other) const

{

    return _id == other._id;      // 账号（学号/工号）在系统内唯一，运算符使用重载，账号在系统内唯一，按账号判断是否同一人

}

bool Person::operator<(const Person& other) const

{

    return _id < other._id;       // 按账号字典序比较，sort 可用  //运算符重载，定义账号字典序比较规则，供 sort 排序使用

}

Person& Person::operator=(const Person& other)

{

    if (this != &other) {  //自赋值判断；返回 *this 可支持连续赋值

        _id = other._id;

        _name = other._name;

        _gender = other._gender;

        _phone = other._phone;

    }

    return *this;

}

// 人员公共信息：学号、姓名、性别、联系方式的读取与设置

const string& Person::id() const { return _id; }  //const 成员函数与返回 const 引用，只读不拷贝，避免复制字符串

const string& Person::name() const { return _name; }

const string& Person::gender() const { return _gender; }

const string& Person::phone() const { return _phone; }

void Person::setId(const string& id) { _id = id; }

void Person::setName(const string& name) { _name = name; }

void Person::setGender(const string& gender) { _gender = gender; }

void Person::setPhone(const string& phone) { _phone = phone; }

ostream& operator<<(ostream& os, const Person& person)

{




















    person.print(os);  //调用虚函数，按对象真实类型动态绑定输出内容

    return os;



}

// Student

Student::Student() {}

Student::Student(const string& id, const string& name,

                 const string& gender, int grade,

                 const string& className, const string& phone)

    : Person(id, name, gender, phone),  //派生类构造，先调用基类构造初始化子对象，再初始化自身成员

      _grade(grade), _className(className)

{

}

// 返回当前角色的身份
string Student::roleName() const { return "学生"; }

// 输出学生的年级、班级等信息
void Student::print(ostream& os) const

{

    Person::print(os);                   // 先输出基类部分  //重写虚函数，复用基类公共输出，再追加角色特有信息

    os << "  年级: " << _grade

       << "  班级: " << _className

       << "  身份: 学生";

}

// 学生年级、班级的读取与设置

int Student::grade() const { return _grade; }

const string& Student::className() const { return _className; }

void Student::setGrade(int grade) { _grade = grade; }

void Student::setClassName(const string& className) { _className = className; }

// Teacher

Teacher::Teacher() {}

Teacher::Teacher(const string& id, const string& name,

                 const string& gender, const string& phone)

    : Person(id, name, gender, phone)

{

}

// 返回当前角色的身份
string Teacher::roleName() const { return "教师"; }

// 输出教师身份及其所辖班级
void Teacher::print(ostream& os) const

{

    Person::print(os);

    os << "  身份: 教师  所辖班级: ";

    if (_classes.empty()) {

        os << "（未分配）";

    }

    for (int i = 0; i < _classes.size(); ++i) {

        os << (i == 0 ? "" : "、") << _classes[i];

    }

}

// 教师所辖班级的读取、添加与归属判断

const vector<string>& Teacher::classes() const { return _classes; }

void Teacher::setClasses(const vector<string>& classes) { _classes = classes; }

void Teacher::addClass(const string& className)

{

    if (!manages(className)) {  //用 vector 持有一组班级，先查重再追加，保证不重复

        _classes.push_back(className);

    }

}

bool Teacher::manages(const string& className) const

{

    for (const string& item : _classes) {  //范围 for 遍历容器，判断班级是否归该教师管理

        if (item == className) {

            return true;

        }

    }

    return false;

}

// Admin

Admin::Admin() {}

Admin::Admin(const string& id, const string& name,

             const string& gender, const string& phone)

    : Person(id, name, gender, phone)

{

}

// 返回当前角色的身份
string Admin::roleName() const { return "超级管理员"; }

// 输出管理员身份信息
void Admin::print(ostream& os) const

{

    Person::print(os);

    os << "  身份: 超级管理员";  //派生类只补充身份标识，无额外字段

}

//课程类与成绩记录类的实现

#include "core/Score.h"

using namespace std;

// Course

Course::Course() {}

//记录课程名与学分
Course::Course(const string& name, double credit)

    : _name(name), _credit(credit)  //构造函数与初始化列表，记录课程名与学分

{

}

// 课程名与学分的读取

const string& Course::name() const { return _name; }

double Course::credit() const { return _credit; }

bool Course::operator<(const Course& other) const { return _name < other._name; }  //运算符重载，课程按名称比较与排序

bool Course::operator==(const Course& other) const { return _name == other._name; }

// ScoreRecord

ScoreRecord::ScoreRecord() {}

// 构造函数：记录学号、课程与分数
ScoreRecord::ScoreRecord(const string& studentId, const string& course, double score)

    : _studentId(studentId), _course(course), _score(score)

{

}

// 成绩记录：学号、课程、分数的读取与设置

const string& ScoreRecord::studentId() const { return _studentId; }

const string& ScoreRecord::course() const { return _course; }

double ScoreRecord::score() const { return _score; }

void ScoreRecord::setScore(double score) { _score = score; }

void ScoreRecord::setCourse(const string& course) { _course = course; }

//判断分数是否在 0~100 之间
bool ScoreRecord::isValidScore(double score)  //静态成员函数，不依赖具体对象，校验分数是否落在 0~100

{

    return score >= 0.0 && score <= 100.0;

}

// 按分数换算单科绩点
double ScoreRecord::gradePoint() const

{

    if (_score < 60.0) {

        return 0.0;                       // 不及格绩点为 0

    }

    // 常见绩点换算：(分数 - 50) / 10，60 分 -> 1.0，90 分 -> 4.0

    double gp = (_score - 50.0) / 10.0;  //成员函数，按 4.0 制把分数换算为绩点，并做上限保护

    if (gp > 5.0) {

        gp = 5.0;                         // 100 分封顶 5.0，避免极端值

    }

    return gp;

}

// 判断是否及格（分数 >= 60）
bool ScoreRecord::passed() const { return _score >= 60.0; }  //const 成员函数，只读判断该科是否及格

bool ScoreRecord::operator<(const ScoreRecord& other) const

{

    return _score < other._score;          // 按分数比较，用于排名排序  //运算符重载，按分数比较，用于成绩排名排序

}

bool ScoreRecord::operator==(const ScoreRecord& other) const

{

    return _studentId == other._studentId && _course == other._course;

}

ostream& operator<<(ostream& os, const ScoreRecord& record)  //运算符重载/友元，直接输出一条成绩记录

{

    os << record._studentId << " " << record._course << " " << record._score;

    return os;

}

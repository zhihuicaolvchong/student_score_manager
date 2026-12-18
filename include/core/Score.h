// Score.h —— 课程类 Course 与成绩记录类 ScoreRecord

// 设计要点：ScoreRecord 是连接“学生”与“课程”的关联类，一条记录 = 某个学生某门课的成绩

// 说明：本头文件只放类声明，成员函数实现见 Score.cpp

#ifndef SCORE_H

#define SCORE_H

#include <string>

#include <iostream>

using namespace std;

// 课程

class Course

{

public:

    // 构造函数：记录课程名与学分
    Course();

    // 构造函数：记录课程名与学分
    Course(const string& name, double credit);

    // 课程名与学分的读取

    const string& name() const;

    double credit() const;

    // 运算符重载：按课程名比较，便于排序与在容器中查找

    bool operator<(const Course& other) const;

    bool operator==(const Course& other) const;

private:

    string _name;   // 课程名，例如 "离散数学"

    double _credit = 0;  // 学分

};

// 成绩记录（关联类）

class ScoreRecord

{

public:

    // 构造函数：记录学号、课程与分数
    ScoreRecord();

    // 构造函数：记录学号、课程与分数
    ScoreRecord(const string& studentId, const string& course, double score);

    // 成绩记录：学号、课程、分数的读取与设置

    const string& studentId() const;

    const string& course() const;

    double score() const;

    void setScore(double score);

    void setCourse(const string& course);

    // 成绩合法性判断：0~100 之间的数字

    static bool isValidScore(double score);

    // 单科绩点：常见换算方式，60 分对应 1.0，每高 1 分加 0.1，不及格为 0

    double gradePoint() const;

    // 是否及格

    bool passed() const;

    // 运算符重载

    bool operator<(const ScoreRecord& other) const;   // 按分数比较，用于排名排序

    bool operator==(const ScoreRecord& other) const;

    friend ostream& operator<<(ostream& os, const ScoreRecord& record);

private:

    string _studentId;   // 学号

    string _course;      // 课程名

    double _score = 0.0;      // 分数

};

#endif // SCORE_H

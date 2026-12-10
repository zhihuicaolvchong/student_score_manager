// ============================================================
// Score.h —— 课程类 Course 与成绩记录类 ScoreRecord
// 对应教材：第3章 3.4.1 关联关系（关联类 SelectedCourse）、第4章 运算符重载
// 设计要点：ScoreRecord 是连接“学生”与“课程”的关联类，一条记录 = 某个学生某门课的成绩
// ============================================================
#ifndef SCORE_H
#define SCORE_H

#include <string>
#include <iostream>

namespace ssm {

// ---------------------------- 课程 ----------------------------
class Course
{
public:
    Course() = default;
    Course(const std::string& name, double credit)
        : _name(name), _credit(credit) {}

    const std::string& name() const { return _name; }
    double credit() const { return _credit; }

    // 运算符重载：按课程名比较，便于在 std::map / std::set 中做键
    bool operator<(const Course& other) const { return _name < other._name; }
    bool operator==(const Course& other) const { return _name == other._name; }

private:
    std::string _name;   // 课程名，例如 "高等数学"
    double _credit = 0;  // 学分
};

// ---------------------------- 成绩记录（关联类） ----------------------------
class ScoreRecord
{
public:
    ScoreRecord() = default;
    ScoreRecord(const std::string& studentId, const std::string& course, double score)
        : _studentId(studentId), _course(course), _score(score) {}

    const std::string& studentId() const { return _studentId; }
    const std::string& course() const { return _course; }
    double score() const { return _score; }

    void setScore(double score) { _score = score; }
    void setCourse(const std::string& course) { _course = course; }

    // 成绩合法性判断：0~100 之间的数字
    static bool isValidScore(double score) { return score >= 0.0 && score <= 100.0; }

    // 单科绩点：常见换算方式，60 分对应 1.0，每高 1 分加 0.1，不及格为 0
    double gradePoint() const;

    // 是否及格
    bool passed() const { return _score >= 60.0; }

    // ---- 运算符重载（第4章）----
    bool operator<(const ScoreRecord& other) const { return _score < other._score; }   // 按分数比较，用于排名排序
    bool operator==(const ScoreRecord& other) const
    {
        return _studentId == other._studentId && _course == other._course;
    }
    friend std::ostream& operator<<(std::ostream& os, const ScoreRecord& record);
    friend class ScoreManager;   // 成绩管理器需要直接修改成绩

private:
    std::string _studentId;   // 学号
    std::string _course;      // 课程名
    double _score = 0.0;      // 分数
};

} // namespace ssm

#endif // SCORE_H
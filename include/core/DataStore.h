// DataStore.h —— 数据仓储层（所有实体的内存容器 + 文件持久化 + 备份恢复）

// 设计要点：DataStore 组合了学生、教师、管理员、课程、成绩、日志等对象集合；

//          所有读写文件的操作集中在此，界面层与业务层都不直接碰文件

// 说明：本头文件只放类声明，成员函数实现见 DataStore.cpp

#ifndef DATASTORE_H

#define DATASTORE_H

#include "core/Person.h"

#include "core/Score.h"

#include "core/LogManager.h"

#include <string>

#include <vector>

using namespace std;

class DataStore

{

public:

    DataStore(const string& dir);

    // 生命周期

    void loadAll();        // 从 data 目录读取全部数据（文件不存在时自动生成示例数据）

    // 把教师、管理员、课程、学生与成绩写回文件
    void saveAll();        // 把内存中的数据写回文件

    // 把成绩写回 scores.txt
    void saveScores();     // 只保存成绩

    // 把学生档案写回 students.txt
    void saveStudents();   // 只保存学生

    // 各实体内存列表的读取（提供可修改与只读两种重载）

    vector<Student>& students();

    const vector<Student>& students() const;

    vector<Teacher>& teachers();

    const vector<Teacher>& teachers() const;

    vector<Admin>& admins();

    const vector<Admin>& admins() const;

    vector<Course>& courses();

    const vector<Course>& courses() const;

    vector<ScoreRecord>& scores();

    const vector<ScoreRecord>& scores() const;

    LogManager& log();

    // 数据目录路径

    const string& dir() const;

    // 查询辅助

    Student* findStudent(const string& id);

    Teacher* findTeacher(const string& id);

    Admin* findAdmin(const string& id);

    Person* findPerson(const string& id, const string& role);

    // 管理员级联删除：删除学生档案及其全部成绩记录，返回是否找到并删除

    bool removeStudentCascade(const string& id);

    // 汇总、去重并排序所有班级名
    vector<string> classNames() const;                       // 所有班级名（去重排序）

    // 返回指定班级的全部学生指针
    vector<Student*> studentsOfClass(const string& className); // 某班全部学生

    // 按序号取课程名
    string courseOfIndex(int index) const;                        // 按序号取课程名

    // 备份与恢复

    bool backupTo(const string& backupDir);      // 把 data 目录复制到备份目录

    // 从备份目录恢复数据
    bool restoreFrom(const string& backupDir);   // 从备份目录恢复数据

private:

    // 从 courses.txt 读取课程
    void loadCourses();

    // 从 students.txt 读取学生档案
    void loadStudents();

    // 从 teachers.txt 读取教师
    void loadTeachers();

    // 从 admins.txt 读取管理员
    void loadAdmins();

    // 从 scores.txt 读取成绩记录
    void loadScores();

    // 首次运行时生成示例账号、档案、课程与成绩
    void ensureSampleData();                          // 首次运行生成示例数据

    // 清空内存中的各集合，便于重新加载
    void resetContainers();

    string _dir;                  // 其他数据文件目录

    string _scoreDir;             // 成绩存档文件目录（scores.txt）

    vector<Student> _students;

    vector<Teacher> _teachers;

    vector<Admin> _admins;

    vector<Course> _courses;

    vector<ScoreRecord> _scores;

    LogManager _log;

};

#endif // DATASTORE_H

// TeacherPage.h —— 教师端界面（业务操作权限）

// 功能：所辖班级学生检索与编辑、成绩录入修改、排名升降序、班级统计、报表导入导出

// 说明：不使用 Q_OBJECT 宏，按钮事件用成员函数指针连接；头文件只放声明，实现见 TeacherPage.cpp

#ifndef TEACHERPAGE_H

#define TEACHERPAGE_H

#include <QWidget>

#include <string>

class QLabel;

class QComboBox;

class QLineEdit;

class QTableWidget;

class DataStore;

class ScoreManager;

class AccountManager;

class Teacher;

class TeacherPage : public QWidget

{

public:

    TeacherPage(DataStore& store, ScoreManager& scoreManager,

                AccountManager& accountManager, Teacher* me,

                QWidget* parent = nullptr);

    // 重新从数据层取数，刷新成绩与名次等显示
    void refresh();      // 重新从数据层取数并刷新各表格

private:

    void buildUi();

    // 加载学生信息表（支持关键词检索）
    void loadStudentTable();    // 学生信息表（支持模糊检索）

    // 加载成绩录入表
    void loadScoreTable();      // 成绩录入表：行学生、列课程

    // 逐格校验并保存成绩
    void saveScores();          // 逐格校验并保存成绩

    // 加载班级排名表
    void loadRanking();         // 排名表

    // 加载班级统计表
    void loadStatistics();      // 班级统计表

    // 批量从文件导入成绩
    void importScores();         // 批量导入成绩

    // 导出学生名单
    void exportClassInfo();      // 导出学生名单

    // 导出全科成绩单
    void exportScoreSheet();     // 导出全科成绩单

    // 导出排名表
    void exportRank();           // 导出排名表

    // 导出统计报表
    void exportStat();           // 导出统计报表

    // 按类型选择对应的导出方法
    void exportByType(const std::string& type);   // 按类型选择对应导出方法

    // 清空检索条件，显示全部学生
    void showAllStudents();       // 清空检索框并显示全部

    // 编辑当前选中学生的档案
    void editSelectedStudent();   // 编辑选中的学生档案

    // 班级切换时刷新对应内容
    void onClassChanged();        // 切换班级后刷新全部表格

    // 排名方式切换时刷新排名表
    void onRankModeChanged();     // 切换排名依据：单科时启用课程下拉

    // 返回当前选中的班级名
    std::string currentClass() const;   // 当前选中的班级名

    DataStore& _store;

    ScoreManager& _scoreManager;

    AccountManager& _accountManager;

    Teacher* _me = nullptr;

    QComboBox* _classBox = nullptr;       // 班级选择

    QLineEdit* _searchEdit = nullptr;     // 学生模糊检索

    QTableWidget* _studentTable = nullptr; // 学生信息表

    QTableWidget* _scoreTable = nullptr; // 成绩录入表

    QComboBox* _rankModeBox = nullptr;    // 总分 / 平均分 / 单科

    QComboBox* _rankOrderBox = nullptr;   // 降序 / 升序

    QComboBox* _rankCourseBox = nullptr;   // 单科排名所选课程

    QTableWidget* _rankTable = nullptr;   // 排名表

    QTableWidget* _statTable = nullptr;    // 班级统计表

};

#endif // TEACHERPAGE_H

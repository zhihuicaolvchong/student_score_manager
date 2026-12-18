// AdminPage.h —— 超级管理员界面（系统最高权限）

// 功能：全局账号管理、学生档案维护、操作日志检索与导出、数据备份恢复

// 说明：不使用 Q_OBJECT 宏，按钮事件用成员函数指针连接；头文件只放声明，实现见 AdminPage.cpp

#ifndef ADMINPAGE_H

#define ADMINPAGE_H

#include <QWidget>

#include <string>

class QLabel;

class QLineEdit;

class QTableWidget;

class DataStore;

class ScoreManager;

class AccountManager;

class Admin;

class AdminPage : public QWidget

{

public:

    // 构造管理员页面
    AdminPage(DataStore& store, ScoreManager& scoreManager,

              AccountManager& accountManager, Admin* me,

              QWidget* parent = nullptr);

    // 重新从数据层取数，刷新成绩与名次等显示
    void refresh();      // 重新从数据层取数并刷新界面

private:

    void buildUi();

    // 加载账号管理表
    void loadAccounts();

    // 加载学生档案表
    void loadStudents();

    // 按关键词加载操作日志
    void loadLogs();

    // 账号管理

    void addAccount();

    // 删除当前选中账号
    void removeAccount();

    // 启用或禁用当前账号
    void toggleAccount();

    // 重置当前账号密码
    void resetPassword();

    // 学生档案

    void addStudent();

    // 编辑当前选中学生档案
    void editStudent();

    // 删除当前学生及其全部成绩
    void removeStudent();

    // 操作日志

    void exportLogs();

    // 清空全部日志
    void clearLogs();

    // 清空关键词，显示全部日志
    void showAllLogs();

    // 数据维护

    void backupData();

    // 从备份目录恢复数据
    void restoreData();

    // 重新从文件加载数据
    void reloadData();

    DataStore& _store;

    ScoreManager& _scoreManager;

    AccountManager& _accountManager;

    Admin* _me = nullptr;

    QTableWidget* _accountTable = nullptr;

    QTableWidget* _studentTable = nullptr;

    QTableWidget* _logTable = nullptr;

    QLineEdit* _logSearchEdit = nullptr;

    QLabel* _dataInfoLabel = nullptr;

};

#endif // ADMINPAGE_H

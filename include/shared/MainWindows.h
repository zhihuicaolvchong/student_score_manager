// MainWindows.h —— 三端主窗口外壳（顶部信息栏 + 对应页面）
// 说明：类声明集中在此；控件创建与信号槽绑定见 MainWindowsUi.cpp，槽函数见 MainWindows.cpp

#ifndef MAINWINDOWS_H
#define MAINWINDOWS_H

#include <QMainWindow>
#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

#include "core/DataStore.h"
#include "core/AccountManager.h"
#include "core/ScoreManager.h"
#include "core/Person.h"
#include "shared/Dialogs.h"
#include "student/StudentPage.h"
#include "admin/AdminPage.h"
#include "teacher/TeacherPage.h"

class StudentWindow : public QMainWindow
{

public:

    // 构造学生主窗口外壳
    StudentWindow(DataStore& store, ScoreManager& scoreManager,
                  AccountManager& accountManager, Student* me,
                  QWidget* parent = nullptr);

    bool logoutRequested() const { return _logoutRequested; }

private:

    void setupUi();          // 创建控件、布局与信号槽绑定

    // 请求退出登录，返回登录页
    void onLogout();

    // 打开改密弹窗并提交修改
    void changePassword();

    DataStore& _store;

    ScoreManager& _scoreManager;

    AccountManager& _accountManager;

    Student* _me = nullptr;

    StudentPage* _page = nullptr;

    bool _logoutRequested = false;

};

class AdminWindow : public QMainWindow
{

public:

    // 构造管理员主窗口外壳
    AdminWindow(DataStore& store, ScoreManager& scoreManager,
                AccountManager& accountManager, Admin* me,
                QWidget* parent = nullptr);

    bool logoutRequested() const { return _logoutRequested; }

private:

    void setupUi();          // 创建控件、布局与信号槽绑定

    // 请求退出登录，返回登录页
    void onLogout();

    // 打开改密弹窗并提交修改
    void changePassword();

    DataStore& _store;

    ScoreManager& _scoreManager;

    AccountManager& _accountManager;

    Admin* _me = nullptr;

    AdminPage* _page = nullptr;

    bool _logoutRequested = false;

};

class TeacherWindow : public QMainWindow
{

public:

    // 构造教师主窗口外壳
    TeacherWindow(DataStore& store, ScoreManager& scoreManager,
                  AccountManager& accountManager, Teacher* me,
                  QWidget* parent = nullptr);

    bool logoutRequested() const { return _logoutRequested; }

private:

    void setupUi();          // 创建控件、布局与信号槽绑定

    // 请求退出登录，返回登录页
    void onLogout();

    // 打开改密弹窗并提交修改
    void changePassword();

    DataStore& _store;

    ScoreManager& _scoreManager;

    AccountManager& _accountManager;

    Teacher* _me = nullptr;

    TeacherPage* _page = nullptr;

    bool _logoutRequested = false;

};

#endif // MAINWINDOWS_H

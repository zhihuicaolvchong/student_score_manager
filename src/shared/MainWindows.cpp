// 三端主窗口外壳：槽函数与退出/改密逻辑

#include "shared/MainWindows.h"

#include "core/Exception.h"

// ---------------- 学生端窗口 ----------------

StudentWindow::StudentWindow(DataStore& store, ScoreManager& scoreManager,
                  AccountManager& accountManager, Student* me,
                  QWidget* parent)
    : QMainWindow(parent),
      _store(store), _scoreManager(scoreManager),  //派生窗口类，初始化列表绑定仓储、管理器与当前用户指针
      _accountManager(accountManager), _me(me)
{

    setupUi();

}

// ---------------- 管理员端窗口 ----------------

AdminWindow::AdminWindow(DataStore& store, ScoreManager& scoreManager,
                AccountManager& accountManager, Admin* me,
                QWidget* parent)
    : QMainWindow(parent),
      _store(store), _scoreManager(scoreManager),
      _accountManager(accountManager), _me(me)
{

    setupUi();

}

// ---------------- 教师端窗口 ----------------

TeacherWindow::TeacherWindow(DataStore& store, ScoreManager& scoreManager,
                  AccountManager& accountManager, Teacher* me,
                  QWidget* parent)
    : QMainWindow(parent),
      _store(store), _scoreManager(scoreManager),
      _accountManager(accountManager), _me(me)
{

    setupUi();

}

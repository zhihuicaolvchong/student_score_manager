// ============================================================
// StudentPage.h —— 学生端界面（只读权限）
// 功能：个人信息查看、成绩与排名查询、个人报表导出、登录记录查看
// ============================================================
#ifndef STUDENTPAGE_H
#define STUDENTPAGE_H

#include <QWidget>
#include <functional>
#include <string>

class QLabel;
class QTableWidget;
class QPushButton;

namespace ssm {
class DataStore;
class ScoreManager;
class AccountManager;
class Student;
}

class StudentPage : public QWidget
{
public:
    StudentPage(ssm::DataStore& store, ssm::ScoreManager& scoreManager,
                ssm::AccountManager& accountManager, ssm::Student* me,
                std::function<void()> onDataChanged = nullptr,
                QWidget* parent = nullptr);

    void refresh();      // 重新从数据层取数并刷新界面

private:
    void buildUi();
    void exportReport();          // 导出个人成绩报表
    void showLoginHistory();      // 查看本人登录记录

    ssm::DataStore& _store;
    ssm::ScoreManager& _scoreManager;
    ssm::AccountManager& _accountManager;
    ssm::Student* _me = nullptr;
    std::function<void()> _onDataChanged;

    QLabel* _infoLabel = nullptr;      // 个人基础信息
    QLabel* _summaryLabel = nullptr;   // 总分/平均分/绩点
    QLabel* _rankLabel = nullptr;      // 班级排名
    QTableWidget* _table = nullptr;    // 成绩明细表
};

#endif // STUDENTPAGE_H
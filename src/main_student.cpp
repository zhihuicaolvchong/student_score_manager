// ============================================================
// main_student.cpp —— 学生端独立版入口（第一阶段交付）
// 只包含学生功能：登录 → 查看个人信息 / 成绩 / 排名 → 导出报表 → 查看登录记录
//
// 设计说明：
//   1. 复用 core 业务层（Person 继承体系、ScoreManager 统计、LogManager 日志）
//   2. 只链接 Qt6::Widgets，不依赖 QtCharts（图表是教师端的功能）
//   3. 登录后强制校验角色，教师/管理员账号在本程序中会被拒绝并提示
// ============================================================
#include <QApplication>
#include <QMainWindow>
#include <QWidget>
#include <QDir>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMessageBox>

#include <string>

#include "ui/AppPaths.h"
#include "ui/LoginDialog.h"
#include "ui/StudentPage.h"
#include "ui/Dialogs.h"
#include "core/DataStore.h"
#include "core/AccountManager.h"
#include "core/ScoreManager.h"
#include "core/Person.h"
#include "core/Exception.h"

// ------------------------------------------------------------
// 学生端主窗口：顶部信息栏 + 学生页面
// ------------------------------------------------------------
class StudentWindow : public QMainWindow
{
public:
    StudentWindow(ssm::DataStore& store, ssm::ScoreManager& scoreManager,
                  ssm::AccountManager& accountManager, ssm::Student* me,
                  QWidget* parent = nullptr)
        : QMainWindow(parent),
          _store(store), _scoreManager(scoreManager),
          _accountManager(accountManager), _me(me)
    {
        setWindowTitle("学生成绩管理系统 - 学生端");
        resize(1000, 680);

        // 顶部信息栏
        QWidget* header = new QWidget(this);
        header->setStyleSheet("background:#2f5d8a;");
        QLabel* label = new QLabel(header);
        label->setTextFormat(Qt::RichText);
        label->setStyleSheet("color:white; font-size:14px; padding:6px;");
        label->setText(QString("欢迎，%1（学生）&nbsp;&nbsp;学号：%2&nbsp;&nbsp;班级：%3")
                           .arg(QString::fromStdString(me->name()))
                           .arg(QString::fromStdString(me->id()))
                           .arg(QString::fromStdString(me->className())));

        QPushButton* passwordButton = new QPushButton("修改密码", header);
        QPushButton* logoutButton = new QPushButton("退出登录", header);

        QHBoxLayout* headerLayout = new QHBoxLayout(header);
        headerLayout->addWidget(label, 1);
        headerLayout->addWidget(passwordButton);
        headerLayout->addWidget(logoutButton);
        headerLayout->setContentsMargins(10, 6, 10, 6);

        _page = new StudentPage(store, scoreManager, accountManager, me, this);

        QWidget* central = new QWidget(this);
        QVBoxLayout* layout = new QVBoxLayout(central);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->addWidget(header);
        layout->addWidget(_page, 1);
        setCentralWidget(central);

        connect(passwordButton, &QPushButton::clicked, this, &StudentWindow::changePassword);
        connect(logoutButton, &QPushButton::clicked, this, &StudentWindow::onLogout);
    }

    bool logoutRequested() const { return _logoutRequested; }

private:
    void onLogout()
    {
        if (QMessageBox::question(this, "退出登录", "确定要退出当前账号吗？")
            == QMessageBox::Yes) {
            _logoutRequested = true;
            _store.log().add(_me->id(), _me->roleName(), "退出登录", "用户主动退出");
            close();
        }
    }

    void changePassword()
    {
        PasswordDialog dialog(this);
        if (dialog.exec() != QDialog::Accepted) {
            return;
        }
        try {
            _accountManager.changePassword(_me->id(),
                                           dialog.oldPassword().toStdString(),
                                           dialog.newPassword().toStdString());
            QMessageBox::information(this, "修改成功", "密码已更新，下次登录请使用新密码");
        } catch (const ssm::AppException& ex) {
            QMessageBox::warning(this, "修改失败", QString::fromUtf8(ex.what()));
        }
    }

    ssm::DataStore& _store;
    ssm::ScoreManager& _scoreManager;
    ssm::AccountManager& _accountManager;
    ssm::Student* _me = nullptr;
    StudentPage* _page = nullptr;
    bool _logoutRequested = false;
};

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    QApplication::setApplicationName("学生成绩管理系统-学生端");

    std::string dataDir = resolveDataDir(argc, argv);

    // 首次运行时数据目录可能不存在，先创建出来，再由 DataStore 生成示例数据
    QDir(QString::fromStdString(dataDir)).mkpath(".");

    try {
        ssm::DataStore store(dataDir);
        store.loadAll();

        ssm::AccountManager accountManager(store);
        accountManager.load();

        ssm::ScoreManager scoreManager(store);

        bool keepRunning = true;
        while (keepRunning) {
            LoginDialog loginDialog(&accountManager);
            loginDialog.setWindowTitle("学生成绩管理系统 - 学生登录");
            if (loginDialog.exec() != QDialog::Accepted) {
                break;
            }

            // 本程序只服务学生：用 dynamic_cast 判断实际类型
            ssm::Student* student = dynamic_cast<ssm::Student*>(loginDialog.user());
            if (student == nullptr) {
                QMessageBox::information(nullptr, "提示",
                    "该账号不是学生账号。\n当前版本仅开放学生端，教师端与管理员端将在后续阶段提供。");
                continue;
            }

            StudentWindow window(store, scoreManager, accountManager, student);
            window.show();
            app.exec();

            keepRunning = window.logoutRequested();
        }
    } catch (const ssm::AppException& ex) {
        QMessageBox::critical(nullptr, "启动失败", QString::fromUtf8(ex.what()));
        return 1;
    } catch (const std::exception& ex) {
        QMessageBox::critical(nullptr, "系统异常", QString::fromUtf8(ex.what()));
        return 1;
    }

    return 0;
}
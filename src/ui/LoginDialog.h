// ============================================================
// LoginDialog.h —— 登录窗口
// 说明：不使用 Q_OBJECT 宏，信号槽全部用 lambda 连接，减少构建复杂度
// ============================================================
#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QDialog>

class QLineEdit;
class QLabel;

namespace ssm {
class AccountManager;
class Person;
}

class LoginDialog : public QDialog
{
public:
    explicit LoginDialog(ssm::AccountManager* accountManager, QWidget* parent = nullptr);

    // 登录成功后返回当前登录用户（基类指针，指向 DataStore 内部对象）
    ssm::Person* user() const { return _user; }

private:
    void attemptLogin();     // 处理登录按钮点击

    ssm::AccountManager* _accountManager = nullptr;
    ssm::Person* _user = nullptr;    // 登录成功的人员对象
    QLineEdit* _idEdit = nullptr;
    QLineEdit* _pwdEdit = nullptr;
    QLabel* _messageLabel = nullptr;
};

#endif // LOGINDIALOG_H
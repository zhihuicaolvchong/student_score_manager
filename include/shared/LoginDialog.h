// LoginDialog.h —— 登录窗口

// 说明：不使用 Q_OBJECT 宏，信号槽用成员函数指针连接，减少构建复杂度

// 本头文件只放类声明，成员函数实现见 LoginDialog.cpp

#ifndef LOGINDIALOG_H

#define LOGINDIALOG_H

#include <QDialog>

class QLineEdit;

class QLabel;

class AccountManager;

class Person;

class LoginDialog : public QDialog

{

public:

    // 构造登录窗口并绑定账号管理器
    explicit LoginDialog(AccountManager* accountManager, QWidget* parent = nullptr);

    // 登录成功后返回当前登录用户（基类指针，指向 DataStore 内部对象）

    Person* user() const;

private:

    void setupUi();          // 创建控件、布局与信号槽绑定

    // 处理登录按钮点击，校验通过后保存当前用户
    void attemptLogin();     // 处理登录按钮点击

    AccountManager* _accountManager = nullptr;

    Person* _user = nullptr;    // 登录成功的人员对象

    QLineEdit* _idEdit = nullptr;

    QLineEdit* _pwdEdit = nullptr;

    QLabel* _messageLabel = nullptr;

};

#endif // LOGINDIALOG_H

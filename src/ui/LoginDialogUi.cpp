// 界面搭建部分：控件创建、布局与信号槽绑定（从对话框源码拆分）

#include "shared/LoginDialog.h"

#include "core/AccountManager.h"

#include "core/Person.h"

#include "core/Exception.h"

#include <QLineEdit>

#include <QLabel>

#include <QPushButton>

#include <QFormLayout>

#include <QVBoxLayout>

#include <QHBoxLayout>

#include <QMessageBox>

#include <QFont>



void LoginDialog::setupUi()

{





    setWindowTitle("学生成绩管理系统 - 登录");



    setFixedSize(380, 260);



    // 标题



    QLabel* title = new QLabel("学生成绩管理系统", this);



    QFont titleFont = title->font();



    titleFont.setPointSize(16);



    titleFont.setBold(true);



    title->setFont(titleFont);



    title->setAlignment(Qt::AlignCenter);



    // 输入区



    _idEdit = new QLineEdit(this);



    _idEdit->setPlaceholderText("学号 / 工号 / 管理员账号");



    _pwdEdit = new QLineEdit(this);



    _pwdEdit->setPlaceholderText("登录密码");



    _pwdEdit->setEchoMode(QLineEdit::Password);   // 密码以圆点显示



    QFormLayout* form = new QFormLayout;



    form->addRow("账号：", _idEdit);



    form->addRow("密码：", _pwdEdit);



    // 提示与按钮



    _messageLabel = new QLabel("初始密码：学生/教师 123456，管理员 admin123", this);



    _messageLabel->setStyleSheet("color:#666;");



    _messageLabel->setWordWrap(true);



    QPushButton* loginButton = new QPushButton("登录", this);



    loginButton->setDefault(true);



    QPushButton* quitButton = new QPushButton("退出", this);



    QHBoxLayout* buttonLayout = new QHBoxLayout;



    buttonLayout->addStretch();



    buttonLayout->addWidget(loginButton);



    buttonLayout->addWidget(quitButton);



    QVBoxLayout* mainLayout = new QVBoxLayout(this);



    mainLayout->addWidget(title);



    mainLayout->addSpacing(10);



    mainLayout->addLayout(form);



    mainLayout->addWidget(_messageLabel);



    mainLayout->addLayout(buttonLayout);



    // 信号槽用成员函数指针连接



    connect(loginButton, &QPushButton::clicked, this, &LoginDialog::attemptLogin);



    connect(quitButton, &QPushButton::clicked, this, &QDialog::reject);



    connect(_pwdEdit, &QLineEdit::returnPressed, this, &LoginDialog::attemptLogin);



    _idEdit->setFocus();



}




// 处理登录按钮点击，校验通过后保存当前用户
void LoginDialog::attemptLogin()



{



    QString id = _idEdit->text().trimmed();



    QString pwd = _pwdEdit->text();



    if (id.isEmpty()) {



        _messageLabel->setText("请输入账号");



        return;



    }



    if (pwd.isEmpty()) {



        _messageLabel->setText("请输入密码");



        return;



    }



    try {



        // 登录失败会抛出 LoginException，在这里统一捕获并提示



        _user = _accountManager->login(id.toStdString(), pwd.toStdString());  //基类指针保存登录成功的人员对象，供主窗口分派界面



        accept();                        // 关闭对话框，返回 Accepted



    } catch (const AppException& ex) {  //try-catch 异常处理，登录失败捕获业务异常并弹窗提示，空输入前置校验



        _messageLabel->setText(QString::fromUtf8(ex.what()));



        QMessageBox::warning(this, "登录失败", QString::fromUtf8(ex.what()));



        _pwdEdit->clear();



        _pwdEdit->setFocus();



    } catch (const std::exception& ex) {



        QMessageBox::critical(this, "系统错误", QString::fromUtf8(ex.what()));



    }



}

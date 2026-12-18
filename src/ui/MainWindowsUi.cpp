// 三端主窗口外壳：控件创建、布局与信号槽绑定（从 MainWindows 拆分）

#include "shared/MainWindows.h"
#include "core/Exception.h"

// ---------------- 学生端窗口 ----------------

void StudentWindow::setupUi()

{

    setWindowTitle("学生成绩管理系统 - 学生端");

    resize(1000, 680);

    QWidget* header = new QWidget(this);

    header->setStyleSheet("background:#2f5d8a;");

    QLabel* label = new QLabel(header);

    label->setTextFormat(Qt::RichText);

    label->setStyleSheet("color:white; font-size:14px; padding:6px;");

    label->setText(QString("欢迎，%1（学生）&nbsp;&nbsp;学号：%2&nbsp;&nbsp;班级：%3")
                       .arg(QString::fromStdString(_me->name()))
                       .arg(QString::fromStdString(_me->id()))
                       .arg(QString::fromStdString(_me->className())));

    QPushButton* passwordButton = new QPushButton("修改密码", header);

    QPushButton* logoutButton = new QPushButton("退出登录", header);

    QHBoxLayout* headerLayout = new QHBoxLayout(header);

    headerLayout->addWidget(label, 1);

    headerLayout->addWidget(passwordButton);

    headerLayout->addWidget(logoutButton);

    headerLayout->setContentsMargins(10, 6, 10, 6);

    _page = new StudentPage(_store, _scoreManager, _accountManager, _me, this);

    QWidget* central = new QWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(central);

    layout->setContentsMargins(0, 0, 0, 0);

    layout->addWidget(header);

    layout->addWidget(_page, 1);

    setCentralWidget(central);

    connect(passwordButton, &QPushButton::clicked, this, &StudentWindow::changePassword);

    connect(logoutButton, &QPushButton::clicked, this, &StudentWindow::onLogout);

}

// ---------------- 管理员端窗口 ----------------

void AdminWindow::setupUi()

{

    setWindowTitle("学生成绩管理系统 - 管理员端");

    resize(1100, 720);

    QWidget* header = new QWidget(this);

    header->setStyleSheet("background:#7a3b3b;");

    QLabel* label = new QLabel(header);

    label->setTextFormat(Qt::RichText);

    label->setStyleSheet("color:white; font-size:14px; padding:6px;");

    label->setText(QString("欢迎，%1（超级管理员）&nbsp;&nbsp;账号：%2")
                       .arg(QString::fromStdString(_me->name()))
                       .arg(QString::fromStdString(_me->id())));

    QPushButton* passwordButton = new QPushButton("修改密码", header);

    QPushButton* logoutButton = new QPushButton("退出登录", header);

    QHBoxLayout* headerLayout = new QHBoxLayout(header);

    headerLayout->addWidget(label, 1);

    headerLayout->addWidget(passwordButton);

    headerLayout->addWidget(logoutButton);

    headerLayout->setContentsMargins(10, 6, 10, 6);

    _page = new AdminPage(_store, _scoreManager, _accountManager, _me, this);

    QWidget* central = new QWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(central);

    layout->setContentsMargins(0, 0, 0, 0);

    layout->addWidget(header);

    layout->addWidget(_page, 1);

    setCentralWidget(central);

    connect(passwordButton, &QPushButton::clicked, this, &AdminWindow::changePassword);

    connect(logoutButton, &QPushButton::clicked, this, &AdminWindow::onLogout);

}

// ---------------- 教师端窗口 ----------------

void TeacherWindow::setupUi()

{

    setWindowTitle("学生成绩管理系统 - 教师端");

    resize(1100, 720);

    QWidget* header = new QWidget(this);

    header->setStyleSheet("background:#3b6e46;");

    QLabel* label = new QLabel(header);

    label->setTextFormat(Qt::RichText);

    label->setStyleSheet("color:white; font-size:14px; padding:6px;");

    label->setText(QString("欢迎，%1（教师）&nbsp;&nbsp;工号：%2")
                       .arg(QString::fromStdString(_me->name()))
                       .arg(QString::fromStdString(_me->id())));

    QPushButton* passwordButton = new QPushButton("修改密码", header);

    QPushButton* logoutButton = new QPushButton("退出登录", header);

    QHBoxLayout* headerLayout = new QHBoxLayout(header);

    headerLayout->addWidget(label, 1);

    headerLayout->addWidget(passwordButton);

    headerLayout->addWidget(logoutButton);

    headerLayout->setContentsMargins(10, 6, 10, 6);

    _page = new TeacherPage(_store, _scoreManager, _accountManager, _me, this);

    QWidget* central = new QWidget(this);

    QVBoxLayout* layout = new QVBoxLayout(central);

    layout->setContentsMargins(0, 0, 0, 0);

    layout->addWidget(header);

    layout->addWidget(_page, 1);

    setCentralWidget(central);

    connect(passwordButton, &QPushButton::clicked, this, &TeacherWindow::changePassword);

    connect(logoutButton, &QPushButton::clicked, this, &TeacherWindow::onLogout);

}


// 请求退出登录，返回登录页
void StudentWindow::onLogout()

{

    if (QMessageBox::question(this, "退出登录", "确定要退出当前账号吗？")
        == QMessageBox::Yes) {

        _logoutRequested = true;

        _store.log().add(_me->id(), _me->roleName(), "退出登录", "用户主动退出");  //交互确认后写退出日志，再关闭窗口返回登录页

        close();

    }

}


// 打开改密弹窗并提交修改
void StudentWindow::changePassword()

{

    PasswordDialog dialog(this);  //模态对话框 exec 取值，调用业务层改密，捕获异常提示

    if (dialog.exec() != QDialog::Accepted) {

        return;

    }

    try {

        _accountManager.changePassword(_me->id(),
                                       dialog.oldPassword().toStdString(),
                                       dialog.newPassword().toStdString());

        QMessageBox::information(this, "修改成功", "密码已更新，下次登录请使用新密码");

    } catch (const AppException& ex) {

        QMessageBox::warning(this, "修改失败", QString::fromUtf8(ex.what()));

    }

}


// 请求退出登录，返回登录页
void AdminWindow::onLogout()

{

    if (QMessageBox::question(this, "退出登录", "确定要退出当前账号吗？")
        == QMessageBox::Yes) {

        _logoutRequested = true;

        _store.log().add(_me->id(), _me->roleName(), "退出登录", "用户主动退出");

        close();

    }

}


// 打开改密弹窗并提交修改
void AdminWindow::changePassword()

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

    } catch (const AppException& ex) {

        QMessageBox::warning(this, "修改失败", QString::fromUtf8(ex.what()));

    }

}


// 请求退出登录，返回登录页
void TeacherWindow::onLogout()

{

    if (QMessageBox::question(this, "退出登录", "确定要退出当前账号吗？")
        == QMessageBox::Yes) {

        _logoutRequested = true;

        _store.log().add(_me->id(), _me->roleName(), "退出登录", "用户主动退出");

        close();

    }

}


// 打开改密弹窗并提交修改
void TeacherWindow::changePassword()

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

    } catch (const AppException& ex) {

        QMessageBox::warning(this, "修改失败", QString::fromUtf8(ex.what()));

    }

}

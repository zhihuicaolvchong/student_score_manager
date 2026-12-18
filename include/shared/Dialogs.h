// Dialogs.h —— 三端通用对话框（仅界面层使用）

//   PasswordDialog : 修改登录密码

//   StudentDialog  : 新增 / 编辑学生档案（管理员与教师共用）

// 说明：不使用 Q_OBJECT 宏，按钮事件用成员函数指针连接；头文件只放声明，实现见 Dialogs.cpp

#ifndef DIALOGS_H

#define DIALOGS_H

#include <QDialog>

#include <QString>

class QLineEdit;

class QComboBox;

class QSpinBox;

class Student;

// 修改密码对话框

class PasswordDialog : public QDialog

{

public:

    explicit PasswordDialog(QWidget* parent = nullptr);

    // 旧密码、新密码输入内容读取

    QString oldPassword() const;

    QString newPassword() const;

private:

    void setupUi();          // 创建控件、布局与信号槽绑定

    // 确定按钮：两次输入的新密码一致才放行

    void onOk();

    QLineEdit* _oldEdit = nullptr;

    QLineEdit* _newEdit = nullptr;

    QLineEdit* _confirmEdit = nullptr;

};

// 学生档案编辑对话框：新增与编辑共用，传入空 student 表示新增

class StudentDialog : public QDialog

{

public:

    // 构造学生信息编辑弹窗
    StudentDialog(QWidget* parent = nullptr, const Student* student = nullptr);

    // 把对话框当前内容组装成一个 Student 值对象返回

    Student value() const;

private:

    void setupUi();          // 创建控件、布局与信号槽绑定

    // 确定按钮：提交前做必填校验

    void onOk();

    QLineEdit* _idEdit = nullptr;

    QLineEdit* _nameEdit = nullptr;

    QComboBox* _genderBox = nullptr;

    QSpinBox* _gradeBox = nullptr;

    QLineEdit* _classEdit = nullptr;

    QLineEdit* _phoneEdit = nullptr;

};

#endif // DIALOGS_H

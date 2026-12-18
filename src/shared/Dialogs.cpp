// 三端通用对话框：槽函数与取值逻辑

#include "shared/Dialogs.h"

#include "core/Person.h"

#include <QLineEdit>

#include <QComboBox>

#include <QSpinBox>

#include <QMessageBox>

// 旧密码、新密码输入内容读取

QString PasswordDialog::oldPassword() const { return _oldEdit->text(); }  //const 取值函数，读取弹窗输入的旧/新密码

QString PasswordDialog::newPassword() const { return _newEdit->text(); }

PasswordDialog::PasswordDialog(QWidget* parent) : QDialog(parent)

{

    setupUi();

}

// 学生档案编辑对话框

StudentDialog::StudentDialog(QWidget* parent, const Student* student)

    : QDialog(parent)

{

    setWindowTitle(student != nullptr ? "编辑学生信息" : "新增学生");  //三元表达式按是否有原对象切换弹窗标题；编辑模式回填信息，主键禁用

    setupUi();

    // 编辑模式回填原有信息，学号作为主键不允许修改

    if (student != nullptr) {

        _idEdit->setText(QString::fromStdString(student->id()));

        _idEdit->setEnabled(false);

        _nameEdit->setText(QString::fromStdString(student->name()));

        _genderBox->setCurrentText(QString::fromStdString(student->gender()));

        _gradeBox->setValue(student->grade());

        _classEdit->setText(QString::fromStdString(student->className()));

        _phoneEdit->setText(QString::fromStdString(student->phone()));

    }

}

// 返回编辑得到的学生对象
Student StudentDialog::value() const  //值语义返回，把表单内容组装成学生对象返回

{

    Student student(_idEdit->text().trimmed().toStdString(),

                    _nameEdit->text().trimmed().toStdString(),

                    _genderBox->currentText().toStdString(),

                    _gradeBox->value(),

                    _classEdit->text().trimmed().toStdString(),

                    _phoneEdit->text().trimmed().toStdString());

    return student;

}

// 界面搭建部分：控件创建、布局与信号槽绑定（从对话框源码拆分）

#include "admin/AdminDialogs.h"

#include <QLineEdit>

#include <QComboBox>

#include <QSpinBox>

#include <QFormLayout>

#include <QVBoxLayout>

#include <QHBoxLayout>

#include <QPushButton>

#include <QMessageBox>



void AccountDialog::setupUi()

{





    setWindowTitle("新增账号");



    setFixedWidth(380);



    _roleBox = new QComboBox(this);



    _roleBox->addItem("学生", "student");



    _roleBox->addItem("教师", "teacher");



    _idEdit = new QLineEdit(this);



    _idEdit->setPlaceholderText("学号 / 工号，作为登录账号");



    _nameEdit = new QLineEdit(this);



    _genderBox = new QComboBox(this);



    _genderBox->addItem("男");



    _genderBox->addItem("女");



    _gradeBox = new QSpinBox(this);



    _gradeBox->setRange(2000, 2100);



    _gradeBox->setValue(2025);



    _classEdit = new QLineEdit(this);



    _classEdit->setPlaceholderText("学生填班级；教师填所辖班级，多个用逗号分隔");



    _phoneEdit = new QLineEdit(this);



    _pwdEdit = new QLineEdit(this);



    _pwdEdit->setText("123456");



    QFormLayout* form = new QFormLayout;



    form->addRow("角色：", _roleBox);



    form->addRow("账号：", _idEdit);



    form->addRow("姓名：", _nameEdit);



    form->addRow("性别：", _genderBox);



    form->addRow("年级：", _gradeBox);



    form->addRow("班级：", _classEdit);



    form->addRow("联系方式：", _phoneEdit);



    form->addRow("初始密码：", _pwdEdit);



    QPushButton* okButton = new QPushButton("确定", this);



    QPushButton* cancelButton = new QPushButton("取消", this);



    QHBoxLayout* buttons = new QHBoxLayout;



    buttons->addStretch();



    buttons->addWidget(okButton);



    buttons->addWidget(cancelButton);



    QVBoxLayout* layout = new QVBoxLayout(this);



    layout->addLayout(form);



    layout->addLayout(buttons);



    connect(_roleBox, &QComboBox::currentIndexChanged, this, &AccountDialog::onRoleChanged);



    connect(okButton, &QPushButton::clicked, this, &AccountDialog::onOk);



    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);



}


// 校验弹窗输入并确认
void AccountDialog::onOk()

{

    if (_idEdit->text().trimmed().size() < 4) {  //表单校验，账号长度、姓名/班级非空、密码长度逐项检查

        QMessageBox::warning(this, "提示", "账号至少 4 位");

        return;

    }

    if (_nameEdit->text().trimmed().isEmpty()) {

        QMessageBox::warning(this, "提示", "姓名不能为空");

        return;

    }

    if (_classEdit->text().trimmed().isEmpty()) {

        QMessageBox::warning(this, "提示", "班级不能为空");

        return;

    }

    if (_pwdEdit->text().size() < 6) {

        QMessageBox::warning(this, "提示", "初始密码至少 6 位");

        return;

    }

    accept();

}



// 角色切换时调整可见的输入项
void AccountDialog::onRoleChanged(int index)  //槽函数，角色切换时按身份调整年级输入项的可用性

{

    // 第 0 项是学生，学生保留年级；教师禁用年级输入框

    _gradeBox->setEnabled(index == 0);

}

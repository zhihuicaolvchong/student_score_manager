// 界面搭建部分：控件创建、布局与信号槽绑定（从对话框源码拆分）

#include "shared/Dialogs.h"

#include <QLineEdit>

#include <QComboBox>

#include <QSpinBox>

#include <QFormLayout>

#include <QVBoxLayout>

#include <QHBoxLayout>

#include <QPushButton>
#include <QMessageBox>

void PasswordDialog::setupUi()

{

    setWindowTitle("修改登录密码");

    setFixedWidth(340);

    _oldEdit = new QLineEdit(this);

    _newEdit = new QLineEdit(this);

    _confirmEdit = new QLineEdit(this);

    _oldEdit->setEchoMode(QLineEdit::Password);

    _newEdit->setEchoMode(QLineEdit::Password);

    _confirmEdit->setEchoMode(QLineEdit::Password);

    _newEdit->setPlaceholderText("至少 6 位");

    QFormLayout* form = new QFormLayout;

    form->addRow("原密码：", _oldEdit);

    form->addRow("新密码：", _newEdit);

    form->addRow("确认密码：", _confirmEdit);

    QPushButton* okButton = new QPushButton("确定", this);

    QPushButton* cancelButton = new QPushButton("取消", this);

    QHBoxLayout* buttons = new QHBoxLayout;

    buttons->addStretch();

    buttons->addWidget(okButton);

    buttons->addWidget(cancelButton);

    QVBoxLayout* layout = new QVBoxLayout(this);

    layout->addLayout(form);

    layout->addLayout(buttons);

    connect(okButton, &QPushButton::clicked, this, &PasswordDialog::onOk);

    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);

}

void StudentDialog::setupUi()

{

    setFixedWidth(380);

    _idEdit = new QLineEdit(this);

    _nameEdit = new QLineEdit(this);

    _genderBox = new QComboBox(this);

    _genderBox->addItem("男");

    _genderBox->addItem("女");

    _gradeBox = new QSpinBox(this);

    _gradeBox->setRange(2000, 2100);

    _gradeBox->setValue(2025);

    _classEdit = new QLineEdit(this);

    _classEdit->setPlaceholderText("例如 专业0001");

    _phoneEdit = new QLineEdit(this);

    _phoneEdit->setPlaceholderText("11 位手机号");

    QFormLayout* form = new QFormLayout;

    form->addRow("学号：", _idEdit);

    form->addRow("姓名：", _nameEdit);

    form->addRow("性别：", _genderBox);

    form->addRow("年级：", _gradeBox);

    form->addRow("班级：", _classEdit);

    form->addRow("联系方式：", _phoneEdit);

    QPushButton* okButton = new QPushButton("确定", this);

    QPushButton* cancelButton = new QPushButton("取消", this);

    QHBoxLayout* buttons = new QHBoxLayout;

    buttons->addStretch();

    buttons->addWidget(okButton);

    buttons->addWidget(cancelButton);

    QVBoxLayout* layout = new QVBoxLayout(this);

    layout->addLayout(form);

    layout->addLayout(buttons);

    connect(okButton, &QPushButton::clicked, this, &StudentDialog::onOk);

    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);

}


// 校验弹窗输入并确认
void PasswordDialog::onOk()

{

    if (_newEdit->text() != _confirmEdit->text()) {  //输入校验，两次新密码一致才允许 accept

        QMessageBox::warning(this, "提示", "两次输入的新密码不一致");

        return;

    }

    accept();

}


// 校验弹窗输入并确认
void StudentDialog::onOk()

{

    if (_idEdit->text().trimmed().size() < 4) {

        QMessageBox::warning(this, "提示", "学号至少 4 位");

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

    accept();

}

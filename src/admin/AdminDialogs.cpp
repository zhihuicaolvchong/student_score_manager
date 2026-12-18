#include "admin/AdminDialogs.h"

#include <QLineEdit>

#include <QComboBox>

#include <QSpinBox>

#include <QFormLayout>

#include <QVBoxLayout>

#include <QHBoxLayout>

#include <QPushButton>

#include <QMessageBox>

// 弹窗填写内容的读取：角色、账号、姓名、性别、年级、班级、联系方式、密码
QString AccountDialog::role() const  //const 取值函数，逐项读取弹窗表单内容

{

    return _roleBox->currentData().toString();

}

// 新增账号对话框

AccountDialog::AccountDialog(QWidget* parent)

    : QDialog(parent)

{

    setupUi();

}

QString AccountDialog::id() const

{

    return _idEdit->text().trimmed();

}

QString AccountDialog::name() const

{

    return _nameEdit->text().trimmed();

}

QString AccountDialog::gender() const

{

    return _genderBox->currentText();

}

int AccountDialog::grade() const

{

    return _gradeBox->value();

}

QString AccountDialog::className() const

{

    return _classEdit->text().trimmed();

}

QString AccountDialog::phone() const

{

    return _phoneEdit->text().trimmed();

}

QString AccountDialog::password() const

{

    return _pwdEdit->text();

}

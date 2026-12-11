// ============================================================
// Dialogs.h —— 学生端通用对话框（仅界面层使用，头文件内联实现）
//   PasswordDialog : 修改登录密码
// 说明：不使用 Q_OBJECT 宏，按钮事件用成员函数指针连接
// ============================================================
#ifndef DIALOGS_H
#define DIALOGS_H

#include <QDialog>
#include <QLineEdit>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QMessageBox>

// ------------------------------------------------------------
// 修改密码对话框
// ------------------------------------------------------------
class PasswordDialog : public QDialog
{
public:
    explicit PasswordDialog(QWidget* parent = nullptr) : QDialog(parent)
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

    QString oldPassword() const { return _oldEdit->text(); }
    QString newPassword() const { return _newEdit->text(); }

private:
    // 确定按钮：两次输入的新密码一致才放行
    void onOk()
    {
        if (_newEdit->text() != _confirmEdit->text()) {
            QMessageBox::warning(this, "提示", "两次输入的新密码不一致");
            return;
        }
        accept();
    }

    QLineEdit* _oldEdit = nullptr;
    QLineEdit* _newEdit = nullptr;
    QLineEdit* _confirmEdit = nullptr;
};

#endif // DIALOGS_H

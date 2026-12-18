// AdminDialogs.h —— 管理员端对话框（新增账号）

//不使用 Q_OBJECT 宏，按钮事件用成员函数指针连接；
#ifndef ADMINDIALOGS_H

#define ADMINDIALOGS_H

#include <QDialog>

#include <QString>

class QLineEdit;

class QComboBox;

class QSpinBox;

// 新增账号对话框：可选择学生或教师角色

class AccountDialog : public QDialog

{

public:

    // 构造账号弹窗
    explicit AccountDialog(QWidget* parent = nullptr);

    // 弹窗填写内容的读取：角色、账号、姓名、性别、年级、班级、联系方式、密码

    QString role() const;      // student / teacher

    QString id() const;

    QString name() const;

    QString gender() const;

    int grade() const;

    QString className() const;

    QString phone() const;

    QString password() const;

private:

    void setupUi();          // 创建控件、布局与信号槽绑定

    // 切换角色，教师没有年级，禁用年级输入框

    void onRoleChanged(int index);

    // 确定按钮，提交前做必填与长度校验

    void onOk();

    QComboBox* _roleBox = nullptr;

    QLineEdit* _idEdit = nullptr;

    QLineEdit* _nameEdit = nullptr;

    QComboBox* _genderBox = nullptr;

    QSpinBox* _gradeBox = nullptr;

    QLineEdit* _classEdit = nullptr;

    QLineEdit* _phoneEdit = nullptr;

    QLineEdit* _pwdEdit = nullptr;

};

#endif // ADMINDIALOGS_H

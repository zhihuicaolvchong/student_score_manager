// 登录窗口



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





Person* LoginDialog::user() const { return _user; }




// 构造登录窗口并绑定账号管理器
LoginDialog::LoginDialog(AccountManager* accountManager, QWidget* parent)



    : QDialog(parent), _accountManager(accountManager)  //构造函数初始化列表，继承 QDialog 并绑定账号管理器



{



    setupUi();



}

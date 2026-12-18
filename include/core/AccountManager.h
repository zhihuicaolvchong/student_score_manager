// AccountManager.h —— 账号管理与登录认证

// 设计要点：账号与人员信息分离管理；登录成功后返回 Person* （基类指针，多态）

// 说明：本头文件只放类声明，成员函数实现见 AccountManager.cpp

#ifndef ACCOUNTMANAGER_H

#define ACCOUNTMANAGER_H

#include "core/Person.h"

#include <string>

#include <vector>

using namespace std;

class DataStore;

// 账号记录：账号 + 密码 + 角色 + 启用状态

struct Account

{

    string id;

    string password;

    string role;      // "student" / "teacher" / "admin"

    bool enabled = true;

};

class AccountManager

{

public:

    // 构造函数：绑定数据仓库
    AccountManager(DataStore& store);

    // 从 accounts.txt 读取全部账号到内存
    void load();     // 从 accounts.txt 读取

    // 把内存中的账号写回 accounts.txt
    void save();     // 写回 accounts.txt

    // 登录：成功返回人员对象的基类指针（指向 DataStore 内部对象，不可 delete）

    // 失败抛出 LoginException，界面捕获后弹窗提示

    Person* login(const string& id, const string& password);

    // 修改密码：校验原密码；成功返回 true

    void changePassword(const string& id,

                        const string& oldPassword,

                        const string& newPassword);

    // 管理员操作

    void addAccount(const string& id, const string& password,

                    const string& role);

    // 删除指定账号
    void removeAccount(const string& id);

    // 启用或禁用账号
    void setEnabled(const string& id, bool enabled);

    // 重置账号密码（默认 123456）
    void resetPassword(const string& id, const string& newPassword = "123456");

    // 账号查询：是否存在、是否启用、所属角色、列表与记录定位

    bool exists(const string& id) const;

    bool isEnabled(const string& id) const;

    string roleOf(const string& id) const;

    const vector<Account>& accounts() const;

    Account* findAccount(const string& id);

    // 权限检查：越权时抛 PermissionException

    static void requireRole(const Person* user, const string& role);

private:

    DataStore& _store;

    vector<Account> _accounts;

};

#endif // ACCOUNTMANAGER_H

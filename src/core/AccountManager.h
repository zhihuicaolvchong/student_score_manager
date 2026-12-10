// ============================================================
// AccountManager.h —— 账号管理与登录认证
// 对应教材：第3章 类与对象（封装、常成员）、第9章 异常处理（登录失败抛异常）
// 设计要点：账号与人员信息分离管理；登录成功后返回 Person* （基类指针，多态）
// ============================================================
#ifndef ACCOUNTMANAGER_H
#define ACCOUNTMANAGER_H

#include "core/Person.h"

#include <string>
#include <vector>

namespace ssm {

class DataStore;

// 账号记录：账号 + 密码 + 角色 + 启用状态
struct Account
{
    std::string id;
    std::string password;
    std::string role;      // "student" / "teacher" / "admin"
    bool enabled = true;
};

class AccountManager
{
public:
    explicit AccountManager(DataStore& store);

    void load();     // 从 accounts.txt 读取
    void save();     // 写回 accounts.txt

    // 登录：成功返回人员对象的基类指针（指向 DataStore 内部对象，不可 delete）
    // 失败抛出 LoginException，界面捕获后弹窗提示
    Person* login(const std::string& id, const std::string& password);

    // 修改密码：校验原密码；成功返回 true
    void changePassword(const std::string& id,
                        const std::string& oldPassword,
                        const std::string& newPassword);

    // ---- 管理员操作 ----
    void addAccount(const std::string& id, const std::string& password,
                    const std::string& role);
    void removeAccount(const std::string& id);
    void setEnabled(const std::string& id, bool enabled);
    void resetPassword(const std::string& id, const std::string& newPassword = "123456");

    // ---- 查询 ----
    bool exists(const std::string& id) const;
    bool isEnabled(const std::string& id) const;
    std::string roleOf(const std::string& id) const;
    const std::vector<Account>& accounts() const { return _accounts; }
    Account* findAccount(const std::string& id);

    // 权限检查：越权时抛 PermissionException
    static void requireRole(const Person* user, const std::string& role);

private:
    DataStore& _store;
    std::vector<Account> _accounts;
};

} // namespace ssm

#endif // ACCOUNTMANAGER_H
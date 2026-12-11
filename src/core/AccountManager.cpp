// ============================================================
// AccountManager.cpp —— 账号管理与登录认证实现
// ============================================================
#include "core/AccountManager.h"
#include "core/DataStore.h"
#include "core/Util.h"
#include "core/Exception.h"

#include <fstream>

namespace ssm {

AccountManager::AccountManager(DataStore& store)
    : _store(store)
{
}

void AccountManager::load()
{
    _accounts.clear();
    std::ifstream fin(_store.dir() + "/accounts.txt");
    if (!fin.is_open()) {
        throw DataException("无法打开账号数据文件：" + _store.dir() + "/accounts.txt");
    }
    std::string line;
    while (std::getline(fin, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::vector<std::string> f = split(line, '|');
        if (f.size() < 4) {
            continue;
        }
        Account account;
        account.id = f[0];
        account.password = f[1];
        account.role = f[2];
        account.enabled = (f[3] == "1");
        _accounts.push_back(account);
    }
}

void AccountManager::save()
{
    std::ofstream fout(_store.dir() + "/accounts.txt", std::ios::trunc);
    if (!fout.is_open()) {
        throw DataException("无法写入账号数据文件：" + _store.dir() + "/accounts.txt");
    }
    fout << "# 账号|密码|角色(student/teacher/admin)|是否启用(1/0)\n";
    for (const Account& account : _accounts) {
        fout << account.id << "|" << account.password << "|" << account.role
             << "|" << (account.enabled ? 1 : 0) << "\n";
    }
}

Account* AccountManager::findAccount(const std::string& id)
{
    for (Account& account : _accounts) {
        if (account.id == id) {
            return &account;
        }
    }
    return nullptr;
}

Person* AccountManager::login(const std::string& id, const std::string& password)
{
    std::string accountId = trim(id);

    Account* account = findAccount(accountId);
    if (account == nullptr) {
        // 账号不存在：记录一次失败登录，再抛出异常
        _store.log().addLoginRecord(accountId, "未知", "失败：账号不存在");
        throw LoginException("账号不存在，请检查学号/工号是否输入正确");
    }
    if (!account->enabled) {
        _store.log().addLoginRecord(accountId, account->role, "失败：账号已禁用");
        throw LoginException("该账号已被管理员禁用，请联系管理员处理");
    }
    if (account->password != password) {
        _store.log().addLoginRecord(accountId, account->role, "失败：密码错误");
        _store.log().add(accountId, account->role, "登录失败", "密码错误");
        throw LoginException("密码错误，请重新输入");
    }

    Person* user = _store.findPerson(accountId, account->role);
    if (user == nullptr) {
        throw LoginException("账号信息与人员档案不匹配，请联系管理员核对数据");
    }

    // 登录成功：写登录记录与操作日志
    _store.log().addLoginRecord(accountId, user->roleName(), "成功");
    _store.log().add(accountId, user->roleName(), "登录", "登录成功");
    return user;
}

void AccountManager::changePassword(const std::string& id,
                                    const std::string& oldPassword,
                                    const std::string& newPassword)
{
    if (newPassword.size() < 6) {
        throw DataException("新密码长度不能少于 6 位");
    }
    if (newPassword == oldPassword) {
        throw DataException("新密码不能与原密码相同");
    }
    Account* account = findAccount(id);
    if (account == nullptr) {
        throw DataException("账号不存在");
    }
    if (account->password != oldPassword) {
        throw LoginException("原密码不正确，无法修改");
    }
    account->password = newPassword;
    save();   // 立即落盘，避免程序异常退出导致密码丢失

    _store.log().add(id, roleOf(id), "修改密码", "密码修改成功");
}

void AccountManager::addAccount(const std::string& id, const std::string& password,
                                const std::string& role)
{
    if (exists(id)) {
        throw DataException("账号 " + id + " 已存在，不能重复创建");
    }
    if (role != "student" && role != "teacher" && role != "admin") {
        throw DataException("角色只能是 student / teacher / admin");
    }
    Account account;
    account.id = id;
    account.password = password;
    account.role = role;
    account.enabled = true;
    _accounts.push_back(account);
    save();
    _store.log().add(id, role, "新增账号", "创建账号，角色 " + role);
}

void AccountManager::removeAccount(const std::string& id)
{
    for (std::vector<Account>::iterator it = _accounts.begin(); it != _accounts.end(); ++it) {
        if (it->id == id) {
            std::string role = it->role;
            _accounts.erase(it);
            save();
            _store.log().add(id, role, "删除账号", "账号已删除");
            return;
        }
    }
    throw DataException("账号不存在，无法删除");
}

void AccountManager::setEnabled(const std::string& id, bool enabled)
{
    Account* account = findAccount(id);
    if (account == nullptr) {
        throw DataException("账号不存在");
    }
    account->enabled = enabled;
    save();
    _store.log().add(id, account->role, enabled ? "启用账号" : "禁用账号",
                     enabled ? "账号已恢复使用" : "账号已停用");
}

void AccountManager::resetPassword(const std::string& id, const std::string& newPassword)
{
    Account* account = findAccount(id);
    if (account == nullptr) {
        throw DataException("账号不存在");
    }
    account->password = newPassword;
    save();
    _store.log().add(id, account->role, "重置密码", "密码已重置为初始密码");
}

bool AccountManager::exists(const std::string& id) const
{
    for (const Account& account : _accounts) {
        if (account.id == id) {
            return true;
        }
    }
    return false;
}

bool AccountManager::isEnabled(const std::string& id) const
{
    for (const Account& account : _accounts) {
        if (account.id == id) {
            return account.enabled;
        }
    }
    return false;
}

std::string AccountManager::roleOf(const std::string& id) const
{
    for (const Account& account : _accounts) {
        if (account.id == id) {
            return account.role;
        }
    }
    return "";
}

void AccountManager::requireRole(const Person* user, const std::string& role)
{
    if (user == nullptr) {
        throw PermissionException("未登录，无法执行该操作");
    }
    // 用角色名反查角色标识，保持与账号数据中的 role 一致
    std::string current;
    if (user->roleName() == "学生") {
        current = "student";
    } else if (user->roleName() == "教师") {
        current = "teacher";
    } else if (user->roleName() == "超级管理员") {
        current = "admin";
    }
    if (current != role) {
        throw PermissionException("越权操作：" + user->roleName() + " 无权执行此功能");
    }
}

} // namespace ssm
// 账号管理与登录认证部分
#include "core/AccountManager.h"

#include "core/DataStore.h"

#include "core/Util.h"

#include "core/Exception.h"

#include <fstream>

using namespace std;

// 构造函数：绑定数据仓库
AccountManager::AccountManager(DataStore& store)

    : _store(store)  //引用成员绑定，构造函数初始化列表绑定数据仓库

{

}

// 从 accounts.txt 读取全部账号到内存
void AccountManager::load()

{

    _accounts.clear();

    ifstream fin(_store.dir() + "/accounts.txt");  //文件流读取账号，split 解析；打开失败抛 DataException

    if (!fin.is_open()) {

        throw DataException("无法打开账号数据文件：" + _store.dir() + "/accounts.txt");

    }

    string line;

    while (getline(fin, line)) {

        line = trim(line);

        if (line.empty() || line[0] == '#') {

            continue;

        }

        vector<string> f = split(line, '|');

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

// 把内存中的账号写回 accounts.txt
void AccountManager::save()

{

    ofstream fout(_store.dir() + "/accounts.txt", ios::trunc);  //ios::trunc 覆写保存，范围 for 遍历账号列表落盘

    if (!fout.is_open()) {

        throw DataException("无法写入账号数据文件：" + _store.dir() + "/accounts.txt");

    }

    fout << "# 账号|密码|角色(student/teacher/admin)|是否启用(1/0)\n";

    for (const Account& account : _accounts) {

        fout << account.id << "|" << account.password << "|" << account.role

             << "|" << (account.enabled ? 1 : 0) << "\n";

    }

}

// 返回账号列表的只读引用
const vector<Account>& AccountManager::accounts() const { return _accounts; }

// 按账号查找账号记录指针
Account* AccountManager::findAccount(const string& id)

{

    for (Account& account : _accounts) {  //范围 for 查找账号，返回指向容器元素的指针；未找到返回 nullptr

        if (account.id == id) {

            return &account;

        }

    }

    return nullptr;

}

// 校验账号、启用状态与密码，成功返回人员对象指针
Person* AccountManager::login(const string& id, const string& password)

{

    string accountId = trim(id);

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

    Person* user = _store.findPerson(accountId, account->role);  //基类指针接收派生类对象，为后续虚函数多态调用做准备

    if (user == nullptr) {

        throw LoginException("账号信息与人员档案不匹配，请联系管理员核对数据");

    }

    // 登录成功：写登录记录与操作日志

    _store.log().addLoginRecord(accountId, user->roleName(), "成功");

    _store.log().add(accountId, user->roleName(), "登录", "登录成功");

    return user;

}

// 校验原密码后修改为新密码
void AccountManager::changePassword(const string& id,

                                    const string& oldPassword,

                                    const string& newPassword)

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

    account->password = newPassword;  //业务校验通过后修改成员，再立即保存

    save();   // 立即保存，避免程序异常退出导致密码丢失

    _store.log().add(id, roleOf(id), "修改密码", "密码修改成功");

}

// 新增账号并保存到内存
void AccountManager::addAccount(const string& id, const string& password,

                                const string& role)

{

    if (exists(id)) {

        throw DataException("账号 " + id + " 已存在，不能重复创建");

    }

    if (role != "student" && role != "teacher" && role != "admin") {  //新增账号前查重并校验角色合法性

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

// 删除指定账号
void AccountManager::removeAccount(const string& id)

{

    for (vector<Account>::iterator it = _accounts.begin(); it != _accounts.end(); ++it) {  //显式迭代器遍历，erase 删除当前元素后由迭代器接续

        if (it->id == id) {

            string role = it->role;

            _accounts.erase(it);

            save();

            _store.log().add(id, role, "删除账号", "账号已删除");

            return;

        }

    }

    throw DataException("账号不存在，无法删除");

}

// 启用或禁用账号
void AccountManager::setEnabled(const string& id, bool enabled)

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

// 重置账号密码

void AccountManager::resetPassword(const string& id, const string& newPassword)

{

    Account* account = findAccount(id);

    if (account == nullptr) {

        throw DataException("账号不存在");

    }

    account->password = newPassword;

    save();

    _store.log().add(id, account->role, "重置密码", "密码已重置为初始密码");

}

// 判断账号是否存在
bool AccountManager::exists(const string& id) const

{

    for (const Account& account : _accounts) {

        if (account.id == id) {

            return true;

        }

    }

    return false;

}

// 判断账号是否处于启用状态
bool AccountManager::isEnabled(const string& id) const

{

    for (const Account& account : _accounts) {

        if (account.id == id) {

            return account.enabled;

        }

    }

    return false;

}

// 返回账号对应的角色
string AccountManager::roleOf(const string& id) const

{

    for (const Account& account : _accounts) {

        if (account.id == id) {

            return account.role;

        }

    }

    return "";

}

// 静态方法：校验当前用户是否具备所需角色，越权则抛出异常
void AccountManager::requireRole(const Person* user, const string& role)  //静态成员函数，不依赖具体对象，越权检查失败抛 PermissionException

{

    if (user == nullptr) {

        throw PermissionException("未登录，无法执行该操作");

    }

    // 用角色名反查角色标识，保持与账号数据中的 role 一致

    string current;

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

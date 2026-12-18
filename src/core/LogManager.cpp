#include "core/LogManager.h"

#include "core/Util.h"

#include <fstream>

#include <iostream>

using namespace std;

// 绑定操作日志与登录记录文件路径
void LogManager::setFiles(const string& logFile, const string& loginFile)

{

    _logFile = logFile;

    _loginFile = loginFile;

}

// 返回操作日志列表的只读引用
const vector<LogEntry>& LogManager::entries() const { return _entries; }

// 把一条日志格式化为可写入文件的字符串
string LogManager::formatEntry(const LogEntry& entry)

{

    // 用 '|' 作为字段分隔符，写入文件时保持一行一条记录

    return entry.time + "|" + entry.user + "|" + entry.role + "|" +  //字符串拼接，字段以 | 分隔，一行一条日志记录

           entry.action + "|" + entry.detail;

}

// 追加一条操作日志并写入文件
void LogManager::add(const string& user, const string& role,

                     const string& action, const string& detail)

{

    LogEntry entry;

    entry.time = nowString();

    entry.user = user;

    entry.role = role;

    entry.action = action;

    entry.detail = detail;

    _entries.push_back(entry);

    // 追加方式打开文件：ios::app 保证已有内容不被覆盖

    ofstream fout(_logFile, ios::app);  //文件流追加模式 ios::app，写日志不覆盖原有内容

    if (fout.is_open()) {

        fout << formatEntry(entry) << "\n";

    }

}

// 启动时从日志文件载入历史记录
void LogManager::load()

{

    _entries.clear();

    _loginEntries.clear();

    // 读取操作日志

    ifstream fin(_logFile);

    if (fin.is_open()) {

        string line;

        while (getline(fin, line)) {

            if (trim(line).empty()) {

                continue;

            }

            vector<string> fields = split(line, '|');  //逐行读取文件并 split 解析字段，格式不完整的行跳过

            if (fields.size() < 5) {

                continue;   // 格式不完整的行直接跳过，避免程序崩溃

            }

            LogEntry entry;

            entry.time = fields[0];

            entry.user = fields[1];

            entry.role = fields[2];

            entry.action = fields[3];

            entry.detail = fields[4];

            _entries.push_back(entry);

        }

    }

    // 读取登录记录

    ifstream lin(_loginFile);

    if (lin.is_open()) {

        string line;

        while (getline(lin, line)) {

            if (trim(line).empty()) {

                continue;

            }

            vector<string> fields = split(line, '|');

            if (fields.size() < 4) {

                continue;

            }

            LogEntry entry;

            entry.time = fields[0];

            entry.user = fields[1];

            entry.role = fields[2];

            entry.action = "登录";

            entry.detail = fields[3];

            _loginEntries.push_back(entry);

        }

    }

}

// 按关键词在日志中模糊查找
vector<LogEntry> LogManager::search(const string& keyword) const

{

    vector<LogEntry> result;

    string key = trim(keyword);

    for (const LogEntry& entry : _entries) {

        // 关键词为空时返回全部；否则在四个字段中做简单子串匹配

        if (key.empty() ||

            entry.user.find(key) != string::npos ||  //string 子串查找 find/npos 做关键词模糊匹配

            entry.role.find(key) != string::npos ||

            entry.action.find(key) != string::npos ||

            entry.detail.find(key) != string::npos) {

            result.push_back(entry);

        }

    }

    return result;

}

// 把日志导出到指定文件，返回导出条数
int LogManager::exportTo(const string& filePath) const

{

    ofstream fout(filePath);  //文件流导出日志报表，返回条数，打不开文件返回 -1

    if (!fout.is_open()) {

        return -1;   // 文件打不开，返回 -1 由界面提示

    }

    fout << "时间|账号|身份|操作|内容\n";

    for (const LogEntry& entry : _entries) {

        fout << formatEntry(entry) << "\n";

    }

    return (int)(_entries.size());

}

// 清空内存与文件中的全部日志
void LogManager::clearAll()

{

    _entries.clear();

    // 用 trunc 模式重新打开即清空文件内容

    ofstream fout(_logFile, ios::trunc);  //ios::trunc 截断模式，重新打开即清空日志文件

    fout.close();

}

// 记录一次登录结果到 login.txt
void LogManager::addLoginRecord(const string& user, const string& role,

                                const string& result)

{

    LogEntry entry;

    entry.time = nowString();

    entry.user = user;

    entry.role = role;

    entry.action = "登录";

    entry.detail = result;

    _loginEntries.push_back(entry);

    ofstream fout(_loginFile, ios::app);  //登录记录单独追加写入，与操作日志分文件保存

    if (fout.is_open()) {

        fout << entry.time << "|" << entry.user << "|" << entry.role

             << "|" << entry.detail << "\n";

    }

}

// 返回指定用户的登录历史
vector<LogEntry> LogManager::loginHistory(const string& user) const

{

    vector<LogEntry> result;

    for (const LogEntry& entry : _loginEntries) {

        if (entry.user == user) {  //范围 for 遍历，按账号筛选个人登录历史

            result.push_back(entry);

        }

    }

    return result;

}

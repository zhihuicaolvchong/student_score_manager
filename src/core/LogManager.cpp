// ============================================================
// LogManager.cpp —— 日志与登录记录的实现
// 说明：日志文件每行格式为  时间|账号|身份|操作|内容
//       登录文件每行格式为  时间|账号|身份|结果
// ============================================================
#include "core/LogManager.h"
#include "core/Util.h"

#include <fstream>
#include <iostream>

namespace ssm {

void LogManager::setFiles(const std::string& logFile, const std::string& loginFile)
{
    _logFile = logFile;
    _loginFile = loginFile;
}

std::string LogManager::formatEntry(const LogEntry& entry)
{
    // 用 '|' 作为字段分隔符，写入文件时保持一行一条记录
    return entry.time + "|" + entry.user + "|" + entry.role + "|" +
           entry.action + "|" + entry.detail;
}

void LogManager::add(const std::string& user, const std::string& role,
                     const std::string& action, const std::string& detail)
{
    LogEntry entry;
    entry.time = nowString();
    entry.user = user;
    entry.role = role;
    entry.action = action;
    entry.detail = detail;

    _entries.push_back(entry);

    // 追加方式打开文件：ios::app 保证已有内容不被覆盖（第5章 文件模式）
    std::ofstream fout(_logFile, std::ios::app);
    if (fout.is_open()) {
        fout << formatEntry(entry) << "\n";
    }
}

void LogManager::load()
{
    _entries.clear();
    _loginEntries.clear();

    // 读取操作日志
    std::ifstream fin(_logFile);
    if (fin.is_open()) {
        std::string line;
        while (std::getline(fin, line)) {
            if (trim(line).empty()) {
                continue;
            }
            std::vector<std::string> fields = split(line, '|');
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
    std::ifstream lin(_loginFile);
    if (lin.is_open()) {
        std::string line;
        while (std::getline(lin, line)) {
            if (trim(line).empty()) {
                continue;
            }
            std::vector<std::string> fields = split(line, '|');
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

std::vector<LogEntry> LogManager::search(const std::string& keyword) const
{
    std::vector<LogEntry> result;
    std::string key = trim(keyword);
    for (const LogEntry& entry : _entries) {
        // 关键词为空时返回全部；否则在四个字段中做简单子串匹配
        if (key.empty() ||
            entry.user.find(key) != std::string::npos ||
            entry.role.find(key) != std::string::npos ||
            entry.action.find(key) != std::string::npos ||
            entry.detail.find(key) != std::string::npos) {
            result.push_back(entry);
        }
    }
    return result;
}

int LogManager::exportTo(const std::string& filePath) const
{
    std::ofstream fout(filePath);
    if (!fout.is_open()) {
        return -1;   // 文件打不开，返回 -1 由界面提示
    }
    fout << "时间|账号|身份|操作|内容\n";
    for (const LogEntry& entry : _entries) {
        fout << formatEntry(entry) << "\n";
    }
    return static_cast<int>(_entries.size());
}

void LogManager::clearAll()
{
    _entries.clear();
    // 用 trunc 模式重新打开即清空文件内容
    std::ofstream fout(_logFile, std::ios::trunc);
    fout.close();
}

void LogManager::addLoginRecord(const std::string& user, const std::string& role,
                                const std::string& result)
{
    LogEntry entry;
    entry.time = nowString();
    entry.user = user;
    entry.role = role;
    entry.action = "登录";
    entry.detail = result;
    _loginEntries.push_back(entry);

    std::ofstream fout(_loginFile, std::ios::app);
    if (fout.is_open()) {
        fout << entry.time << "|" << entry.user << "|" << entry.role
             << "|" << entry.detail << "\n";
    }
}

std::vector<LogEntry> LogManager::loginHistory(const std::string& user) const
{
    std::vector<LogEntry> result;
    for (const LogEntry& entry : _loginEntries) {
        if (entry.user == user) {
            result.push_back(entry);
        }
    }
    return result;
}

} // namespace ssm
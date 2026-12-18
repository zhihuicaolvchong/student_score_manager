// LogManager.h —— 全流程操作日志 + 登录记录

// 设计要点：日志在内存中用 vector 保存，同时追加写入 logs.txt；

//          提供按关键词/账号检索、导出为 TXT、清空（仅管理员可用）等能力

// 说明：本头文件只放类声明，成员函数实现见 LogManager.cpp

#ifndef LOGMANAGER_H

#define LOGMANAGER_H

#include <string>

#include <vector>

using namespace std;

// 一条日志记录：时间、账号、身份、操作类型、具体内容

struct LogEntry

{

    string time;    // 操作时间 "2026-12-08 15:30:00"

    string user;    // 操作账号（学号/工号）

    string role;    // 身份：学生 / 教师 / 超级管理员

    string action;  // 操作类型：登录、成绩录入、导出、修改密码……

    string detail;  // 具体描述

};

class LogManager

{

public:

    // 指定日志文件与登录记录文件的路径（数据目录由 DataStore 决定）

    void setFiles(const string& logFile, const string& loginFile);

    // 日志写入与读取

    void add(const string& user, const string& role,

             const string& action, const string& detail);

    // 启动时从日志文件载入历史记录
    void load();                       // 启动时从文件载入历史日志

    // 返回操作日志列表的只读引用
    const vector<LogEntry>& entries() const;

    // 按关键词（同时匹配账号、操作类型、内容）检索；keyword 为空表示不过滤

    vector<LogEntry> search(const string& keyword) const;

    // 导出全部日志到指定 TXT 文件，成功返回写入条数

    int exportTo(const string& filePath) const;

    // 清空日志（仅超级管理员调用），同时清空文件内容

    void clearAll();

    // 登录记录

    void addLoginRecord(const string& user, const string& role,

                        const string& result);

    // 返回指定用户的登录历史
    vector<LogEntry> loginHistory(const string& user) const;

private:

    // 把一条日志格式化为可写入文件的字符串
    static string formatEntry(const LogEntry& entry);

    string _logFile;      // logs.txt

    string _loginFile;    // login.txt

    vector<LogEntry> _entries;

    vector<LogEntry> _loginEntries;

};

#endif // LOGMANAGER_H

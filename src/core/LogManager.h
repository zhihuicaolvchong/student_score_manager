// ============================================================
// LogManager.h —— 全流程操作日志 + 登录记录
// 对应教材：第3章 类与对象（组合、静态成员思路）、第5章 文件流（ofstream/ifstream 追加与读取）
// 设计要点：日志在内存中用 vector 保存，同时追加写入 logs.txt；
//          提供按关键词/账号检索、导出为 TXT、清空（仅管理员可用）等能力
// ============================================================
#ifndef LOGMANAGER_H
#define LOGMANAGER_H

#include <string>
#include <vector>

namespace ssm {

// 一条日志记录：时间、账号、身份、操作类型、具体内容
struct LogEntry
{
    std::string time;    // 操作时间 "2026-12-08 15:30:00"
    std::string user;    // 操作账号（学号/工号）
    std::string role;    // 身份：学生 / 教师 / 超级管理员
    std::string action;  // 操作类型：登录、成绩录入、导出、修改密码……
    std::string detail;  // 具体描述
};

class LogManager
{
public:
    // 指定日志文件与登录记录文件的路径（数据目录由 DataStore 决定）
    void setFiles(const std::string& logFile, const std::string& loginFile);

    // ---- 日志写入与读取 ----
    void add(const std::string& user, const std::string& role,
             const std::string& action, const std::string& detail);
    void load();                       // 启动时从文件载入历史日志
    const std::vector<LogEntry>& entries() const { return _entries; }

    // 按关键词（同时匹配账号、操作类型、内容）检索；keyword 为空表示不过滤
    std::vector<LogEntry> search(const std::string& keyword) const;

    // 导出全部日志到指定 TXT 文件，成功返回写入条数
    int exportTo(const std::string& filePath) const;

    // 清空日志（仅超级管理员调用），同时清空文件内容
    void clearAll();

    // ---- 登录记录 ----
    void addLoginRecord(const std::string& user, const std::string& role,
                        const std::string& result);
    std::vector<LogEntry> loginHistory(const std::string& user) const;

private:
    static std::string formatEntry(const LogEntry& entry);

    std::string _logFile;      // logs.txt
    std::string _loginFile;    // login.txt
    std::vector<LogEntry> _entries;
    std::vector<LogEntry> _loginEntries;
};

} // namespace ssm

#endif // LOGMANAGER_H
// ============================================================
// Util.h —— 通用小工具函数（字符串分割、时间戳、格式化输出）
// 对应教材：第2章（函数、引用、默认形参值）、第5章（格式控制、字符串流）
// ============================================================
#ifndef UTIL_H
#define UTIL_H

#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <cstdlib>

namespace ssm {

// 按分隔符切分字符串，例如 split("张三|男", '|') -> {"张三", "男"}
// 返回值为值传递，函数内部用局部对象构造，无需手动管理内存
inline std::vector<std::string> split(const std::string& text, char delim)
{
    std::vector<std::string> parts;
    std::istringstream iss(text);      // 字符串流：把字符串当成输入流来解析（第5章）
    std::string item;
    while (std::getline(iss, item, delim)) {
        parts.push_back(item);
    }
    // 处理末尾缺少分隔符时 getline 取不到最后一段的情况
    if (!text.empty() && text.back() == delim) {
        parts.push_back("");
    }
    return parts;
}

// 去除首尾空白字符（空格、制表符、回车）
inline std::string trim(const std::string& text)
{
    const char* ws = " \t\r\n";
    std::string::size_type begin = text.find_first_not_of(ws);
    if (begin == std::string::npos) {
        return "";
    }
    std::string::size_type end = text.find_last_not_of(ws);
    return text.substr(begin, end - begin + 1);
}

// 取当前时间字符串，默认格式 "2026-12-08 15:30:00"，用于日志与登录记录
inline std::string nowString(const char* format = "%Y-%m-%d %H:%M:%S")
{
    std::time_t t = std::time(nullptr);
    std::tm local{};
#if defined(_WIN32)
    localtime_s(&local, &t);           // Windows 的安全版本
#else
    localtime_r(&t, &local);
#endif
    char buf[64] = {0};
    std::strftime(buf, sizeof(buf), format, &local);
    return std::string(buf);
}

// 把字符串安全地转成 double：转换成功返回 true
inline bool toDouble(const std::string& text, double& value)
{
    std::istringstream iss(trim(text));
    double temp = 0.0;
    iss >> temp;
    if (iss.fail()) {                  // 流的内部状态：转换失败时置 failbit（第5章）
        return false;
    }
    iss >> std::ws;
    if (!iss.eof()) {                  // 还有残留字符，说明不是纯数字，例如 "88abc"
        return false;
    }
    value = temp;
    return true;
}

// 把 double 转成保留 prec 位小数的字符串，用于报表对齐输出
// 利用 ostringstream + fixed + setprecision 实现（第5章 格式控制）
inline std::string toFixed(double value, int prec = 2)
{
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(prec) << value;
    return oss.str();
}

// 判断字符串是否全部为数字（用于校验学号、工号等）
inline bool isAllDigits(const std::string& text)
{
    if (text.empty()) {
        return false;
    }
    for (char ch : text) {
        if (ch < '0' || ch > '9') {
            return false;
        }
    }
    return true;
}

// 把报表行按固定宽度拼接，配合 std::setw 输出整齐的文本表格
// widths 中每个元素表示对应列宽度，values 为各列内容
inline std::string padRow(const std::vector<std::string>& values,
                          const std::vector<int>& widths)
{
    std::ostringstream oss;
    for (std::size_t i = 0; i < values.size(); ++i) {
        int width = (i < widths.size()) ? widths[i] : 12;
        // 中文字符占两个字节宽度，简单按“字符个数”处理即可满足课设需求
        oss << std::left << std::setw(width) << values[i];
    }
    return oss.str();
}

} // namespace ssm

#endif // UTIL_H
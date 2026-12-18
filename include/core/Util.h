// Util.h —— 通用小工具函数声明

// 说明：函数实现见 Util.cpp

#ifndef UTIL_H

#define UTIL_H

#include <string>

#include <vector>

#include <sstream>

#include <iomanip>

#include <ctime>

#include <cstdlib>

using namespace std;

// 按分隔符切分字符串，例如 split("A|男", '|') -> {"A", "男"}

vector<string> split(const string& text, char delim);

// 去除首尾空白字符（空格、制表符、回车）

string trim(const string& text);

// 取当前时间字符串，默认格式 "2026-12-08 15:30:00"，用于日志与登录记录

string nowString(const char* format = "%Y-%m-%d %H:%M:%S");

// 把字符串安全地转成 double：转换成功返回 true

bool toDouble(const string& text, double& value);

// 把 double 转成保留 prec 位小数的字符串，用于报表对齐输出

string toFixed(double value, int prec = 2);

// 判断字符串是否全部为数字（用于校验学号、工号等）

bool isAllDigits(const string& text);

// 把报表行按固定宽度拼接，配合 setw 输出整齐的文本表格

string padRow(const vector<string>& values,

                   const vector<int>& widths);

#endif // UTIL_H

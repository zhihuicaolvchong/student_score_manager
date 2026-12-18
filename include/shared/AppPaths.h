// AppPaths.h —— 数据目录定位（界面层/入口共用的小工具）

// 本头文件只放函数声明，实现见 AppPaths.cpp

#ifndef APPPATHS_H

#define APPPATHS_H

#include <string>

// 依次检查候选目录，返回第一个包含 students.txt 的目录；

// 都不存在时返回可执行文件旁的 data 目录（首次运行会自动生成示例数据）

std::string resolveDataDir(int argc, char* argv[]);

#endif // APPPATHS_H

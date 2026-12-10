// ============================================================
// AppPaths.h —— 数据目录定位（界面层/入口共用的小工具）
// ============================================================
#ifndef APPPATHS_H
#define APPPATHS_H

#include <QString>
#include <QStringList>
#include <QDir>
#include <QFile>
#include <QCoreApplication>

#include <string>

// 依次检查候选目录，返回第一个包含 students.txt 的目录；
// 都不存在时返回可执行文件旁的 data 目录（首次运行会自动生成示例数据）
inline std::string resolveDataDir(int argc, char* argv[])
{
    if (argc > 1) {
        return std::string(argv[1]);      // 命令行参数优先（教材第5章 命令行参数）
    }

    QString appDir = QCoreApplication::applicationDirPath();
    QStringList candidates;
    candidates << appDir + "/data"
               << QDir::currentPath() + "/data"
               << appDir + "/../data"
               << appDir + "/../../data";

    for (const QString& path : candidates) {
        if (QFile::exists(path + "/students.txt")) {
            return path.toStdString();
        }
    }
    return (appDir + "/data").toStdString();
}

#endif // APPPATHS_H
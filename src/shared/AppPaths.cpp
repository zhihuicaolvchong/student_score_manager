// 数据目录定位

#include "shared/AppPaths.h"

#include <fstream>

#include <string>

namespace {  //匿名命名空间，内部辅助函数不对外暴露，避免符号冲突

// 以读方式尝试打开，判断数据文件是否存在

bool fileExists(const std::string& path)
{

    std::ifstream fin(path.c_str());

    return fin.is_open();

}

} // namespace

// 解析数据目录路径（命令行参数或默认目录）
std::string resolveDataDir(int argc, char* argv[])  //命令行参数 argc/argv 解析；候选目录遍历查找数据文件
{

    // 命令行参数优先指定数据目录

    if (argc > 1) {

        return std::string(argv[1]);

    }

    // 依次检查候选目录，返回第一个包含 students.txt 的目录

    const char* candidates[] = {"./data", "data", "../data", "../../data"};

    for (int i = 0; i < 4; ++i) {

        std::string marker = std::string(candidates[i]) + "/students.txt";

        if (fileExists(marker)) {

            return candidates[i];

        }

    }

    // 都不存在时返回默认目录，首次运行由 DataStore 生成示例数据

    return "./data";

}

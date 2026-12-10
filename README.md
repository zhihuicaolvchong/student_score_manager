# 学生成绩管理系统 · 学生端（C++ / Qt6）

面向对象程序设计（C++）课程实践项目，**第一阶段交付学生端**。基于 **C++17 + Qt 6 Widgets** 实现，
学生登录后只能查看本人信息、成绩、绩点、班级排名，导出个人报表与查看登录记录，不能修改任何数据。

业务层 `src/core` 不依赖 Qt，界面层 `src/ui` 只做展示与交互；数据以文本文件持久化，不依赖数据库。

## 学生端功能

- **登录认证**：校验账号、密码与启用状态；非学生账号在本程序中被拒绝并提示
- **个人信息查看**：学号、姓名、性别、年级、班级、联系方式（只读）
- **学业统计**：总分、平均分、学分加权绩点、已通过科目数、班级总分排名
- **成绩明细表**：课程、学分、成绩、单科绩点、单科班级排名；不及格成绩标红
- **个人报表导出**：一键导出本人成绩 TXT 报表，文件名自动带学号、姓名与日期
- **登录记录**：查看本人历史登录时间、身份与结果
- **修改密码**：校验原密码后更新登录密码
- **只读保证**：成绩表禁止编辑，所有写入操作在学生端均不可用

## 环境要求

| 项目 | 版本 |
|---|---|
| 编译器 | MinGW 13.1.0 或 MSVC 2022（需支持 C++17） |
| Qt | Qt 6.5 及以上（只需 Widgets 模块） |
| CMake | 3.16 及以上 |
| 构建工具 | Ninja 或 Visual Studio 生成器 |

## 构建

### 命令行（MinGW + Ninja）

```powershell
$env:PATH="D:\Qt\Tools\mingw1310_64\bin;D:\Qt\Tools\CMake_64\bin;D:\Qt\Tools\Ninja;$env:PATH"

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release `
      -DCMAKE_PREFIX_PATH="D:/Qt/6.12.0/mingw_64" `
      -DCMAKE_CXX_COMPILER="D:/Qt/Tools/mingw1310_64/bin/g++.exe"
cmake --build build
```

也可直接运行脚本：

```powershell
.\build.ps1 -QtPath "D:\Qt\6.12.0\mingw_64"
```

### Qt Creator

直接打开根目录的 `CMakeLists.txt`，选择 Qt 6.x MinGW 套件，点击“构建”即可。

## 运行

```powershell
$env:PATH="D:\Qt\6.12.0\mingw_64\bin;$env:PATH"
.\build\StudentScoreManager.exe
```

首次运行若检测不到 `data/students.txt`，程序会自动生成一份示例数据。

### 演示账号（学生）

| 角色 | 账号 | 密码 |
|---|---|---|
| 学生 | 2025001 ~ 2025012 | 123456 |

> 本版本仅开放学生端；教师、管理员账号登录会被拒绝，对应功能在后续阶段补充。

## 数据文件

`data/` 目录下每行一条记录，字段以 `|` 分隔，首行为注释行（`#` 开头）：

```
students.txt  学号|姓名|性别|年级|班级|联系方式
courses.txt   课程名|学分
scores.txt    学号|课程名|分数
accounts.txt  账号|密码|角色(student/teacher/admin)|是否启用(1/0)
logs.txt      时间|账号|身份|操作|内容
login.txt     时间|账号|身份|结果
```

也可以把数据目录放在别处，运行时传入路径：`StudentScoreManager.exe D:\myData`。

## 项目结构

```
├── CMakeLists.txt
├── build.ps1                 # 一键构建脚本
├── src/
│   ├── main_student.cpp      # 学生端入口（登录 → 主窗口）
│   ├── core/                 # 业务层（不依赖 Qt）
│   │   ├── Person.*          Person 抽象基类 + Student / Teacher / Admin 继承体系
│   │   ├── Score.*           课程 Course、成绩记录 ScoreRecord（关联类）
│   │   ├── DataStore.*      数据容器 + 文件持久化 + 备份恢复
│   │   ├── AccountManager.* 登录认证、改密、账号查询、越权检查
│   │   ├── ScoreManager.*   成绩校验、排名、统计、报表导出
│   │   ├── LogManager.*     操作日志与登录记录
│   │   ├── Exception.h      自定义异常体系
│   │   └── Util.h           字符串/时间/格式化工具
│   └── ui/                   # 界面层（Qt Widgets）
│       ├── LoginDialog.*     登录窗口
│       ├── StudentPage.*      学生端页面
│       ├── Dialogs.h          修改密码对话框
│       └── AppPaths.h         数据目录定位
├── data/                     示例数据
└── docs/                     设计文档、学生模块说明、截图
```

## 设计要点

- **三层分离**：`core` 只做业务与数据，`ui` 只做展示与交互，入口只负责装配；业务层不含一行 Qt 代码。
- **继承与多态**：`Person` 为抽象基类（纯虚 `roleName()`、虚析构），登录返回 `Person*`，用 `dynamic_cast` 校验学生身份。
- **关联类**：`ScoreRecord` 连接学生与课程，避免把成绩硬塞进 `Student` 成员。
- **异常处理**：`AppException` 派生出成绩越界、登录失败、数据文件异常、越权操作四类，界面统一捕获弹窗提示。
- **只读约束**：成绩表 `setEditTriggers(NoEditTriggers)`，学生端不暴露任何写入入口。

## 文档

- [设计文档（类图 / 架构 / 异常体系）](docs/设计文档.md)
- [学生模块设计与实现说明](docs/学生模块说明.md)
- [项目进度记录](项目进度.md)

## 许可

[MIT](LICENSE)

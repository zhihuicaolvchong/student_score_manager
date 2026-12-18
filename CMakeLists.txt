# 学生成绩管理系统 —— CMake 构建脚本
# 课程：面向对象程序设计（C++）课程实践项目
# 目录约定：
#   include/core  三端共享的业务层（不依赖 Qt）
#   include/shared 三端共享界面（登录、修改密码对话框、路径定位）
#   include/student 学生端界面
#   include/teacher  教师端界面
#   include/admin   管理员端界面
#   src 与 include 一一对应；业务层不依赖 Qt，界面层使用 Qt 6 Widgets
#   src/ui 界面搭建层：控件创建、布局与信号槽绑定
cmake_minimum_required(VERSION 3.16)

project(StudentScoreManager VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt 的 moc 自动处理
set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# 只需要 Widgets；图表模块（Qt6::Charts）属于后续教师端功能
find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

# 头文件分组（仅用于 IDE 分组，参与编译的是源文件）
set(CORE_HEADERS
    include/core/Person.h
    include/core/Score.h
    include/core/LogManager.h
    include/core/DataStore.h
    include/core/AccountManager.h
    include/core/ScoreManager.h
    include/core/Exception.h
    include/core/Util.h
)

set(SHARED_HEADERS
    include/shared/LoginDialog.h
    include/shared/Dialogs.h
    include/shared/MainWindows.h
    include/shared/AppPaths.h
)

set(STUDENT_HEADERS
    include/student/StudentPage.h
)

set(ADMIN_HEADERS
    include/admin/AdminPage.h
    include/admin/AdminDialogs.h
)

set(TEACHER_HEADERS
    include/teacher/TeacherPage.h
)

# 源文件分组
# 业务层：与界面无关，可单独复用
set(CORE_SOURCES
    src/core/Person.cpp
    src/core/Score.cpp
    src/core/LogManager.cpp
    src/core/DataStore.cpp
    src/core/AccountManager.cpp
    src/core/ScoreManager.cpp
    src/core/Exception.cpp
    src/core/Util.cpp
)

set(SHARED_SOURCES
    src/shared/LoginDialog.cpp
    src/shared/Dialogs.cpp
    src/shared/MainWindows.cpp
    src/shared/AppPaths.cpp
)

set(STUDENT_SOURCES
    src/student/StudentPage.cpp
)

set(ADMIN_SOURCES
    src/admin/AdminPage.cpp
    src/admin/AdminDialogs.cpp
)

set(TEACHER_SOURCES
    src/teacher/TeacherPage.cpp
)

# 界面搭建层：控件创建、布局与信号槽绑定，统一放在 src/ui 目录
set(UI_SOURCES
    src/ui/LoginDialogUi.cpp
    src/ui/DialogsUi.cpp
    src/ui/MainWindowsUi.cpp
    src/ui/StudentPageUi.cpp
    src/ui/TeacherPageUi.cpp
    src/ui/AdminPageUi.cpp
    src/ui/AdminDialogsUi.cpp
)

# 可执行文件：统一入口，按登录角色分派学生端 / 教师端 / 管理员端
add_executable(StudentScoreManager
    src/main.cpp
    ${CORE_SOURCES}
    ${SHARED_SOURCES}
    ${STUDENT_SOURCES}
    ${TEACHER_SOURCES}
    ${ADMIN_SOURCES}
    ${UI_SOURCES}
    ${CORE_HEADERS}
    ${SHARED_HEADERS}
    ${STUDENT_HEADERS}
    ${TEACHER_HEADERS}
    ${ADMIN_HEADERS}
)
target_include_directories(StudentScoreManager PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(StudentScoreManager PRIVATE Qt6::Widgets)

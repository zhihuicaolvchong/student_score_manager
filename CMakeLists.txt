# ============================================================
# 学生成绩管理系统 —— CMake 构建脚本（学生端第一阶段）
# 课程：面向对象程序设计（C++）课程实践项目
#
# 本阶段只交付学生端：登录 → 查看个人信息 / 成绩 / 排名 → 导出报表 → 查看登录记录
# 业务层（src/core）不依赖 Qt；界面层（src/ui）使用 Qt 6 Widgets，不依赖 QtCharts
# ============================================================
cmake_minimum_required(VERSION 3.16)

project(StudentScoreManager VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt 的 moc 自动处理
set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)

# 学生端只需要 Widgets；图表模块（Qt6::Charts）属于后续教师端功能
find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

# ------------------------------------------------------------
# 源文件分组
# ------------------------------------------------------------
# 业务层：与界面无关，可单独复用
set(CORE_SOURCES
    src/core/Person.cpp
    src/core/Score.cpp
    src/core/LogManager.cpp
    src/core/DataStore.cpp
    src/core/AccountManager.cpp
    src/core/ScoreManager.cpp
)

# 可执行文件：学生端
add_executable(StudentScoreManager
    src/main_student.cpp
    ${CORE_SOURCES}
    src/ui/LoginDialog.cpp
    src/ui/StudentPage.cpp
)
target_include_directories(StudentScoreManager PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(StudentScoreManager PRIVATE Qt6::Widgets)

# 构建完成后把 data 目录复制到可执行文件旁，双击即可运行
add_custom_command(TARGET StudentScoreManager POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_CURRENT_SOURCE_DIR}/data
            $<TARGET_FILE_DIR:StudentScoreManager>/data
)

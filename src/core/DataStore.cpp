// ============================================================
// DataStore.cpp —— 数据仓储层实现
// 文件格式（每行一条记录，字段用 '|' 分隔）：
//   courses.txt  : 课程名|学分
//   students.txt : 学号|姓名|性别|年级|班级|联系方式
//   teachers.txt : 工号|姓名|性别|联系方式|班级1,班级2
//   admins.txt   : 账号|姓名|性别|联系方式
//   scores.txt   : 学号|课程名|分数
// ============================================================
#include "core/DataStore.h"
#include "core/Util.h"
#include "core/Exception.h"

#include <fstream>
#include <filesystem>
#include <algorithm>
#include <iostream>

namespace ssm {

DataStore::DataStore(const std::string& dir)
    : _dir(dir)
{
    // 让日志管理器也使用同一个数据目录
    _log.setFiles(_dir + "/logs.txt", _dir + "/login.txt");
}

void DataStore::resetContainers()
{
    _students.clear();
    _teachers.clear();
    _admins.clear();
    _courses.clear();
    _scores.clear();
}

void DataStore::loadAll()
{
    resetContainers();

    // 数据目录不存在时先创建（C++17 std::filesystem）
    std::error_code ec;
    std::filesystem::create_directories(_dir, ec);

    ensureSampleData();   // 首次运行写出一份示例数据，保证程序打开就能登录

    loadCourses();
    loadStudents();
    loadTeachers();
    loadAdmins();
    loadScores();
    _log.load();
}

void DataStore::loadCourses()
{
    std::ifstream fin(_dir + "/courses.txt");
    if (!fin.is_open()) {
        throw DataException("无法打开课程数据文件：" + _dir + "/courses.txt");
    }
    std::string line;
    while (std::getline(fin, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;   // 跳过空行与注释行
        }
        std::vector<std::string> fields = split(line, '|');
        if (fields.size() < 2) {
            continue;
        }
        double credit = 0.0;
        if (!toDouble(fields[1], credit)) {
            continue;
        }
        _courses.emplace_back(fields[0], credit);
    }
}

void DataStore::loadStudents()
{
    std::ifstream fin(_dir + "/students.txt");
    if (!fin.is_open()) {
        throw DataException("无法打开学生数据文件：" + _dir + "/students.txt");
    }
    std::string line;
    while (std::getline(fin, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::vector<std::string> f = split(line, '|');
        if (f.size() < 6) {
            continue;
        }
        int grade = 0;
        try {
            grade = std::stoi(f[3]);
        } catch (const std::exception&) {
            grade = 0;   // 年级字段异常时按 0 处理，不让整个文件加载失败
        }
        _students.emplace_back(f[0], f[1], f[2], grade, f[4], f[5]);
    }
    std::sort(_students.begin(), _students.end());   // 需要 Person::operator<
}

void DataStore::loadTeachers()
{
    std::ifstream fin(_dir + "/teachers.txt");
    if (!fin.is_open()) {
        return;   // 教师文件缺失不致命，允许后续由管理员添加
    }
    std::string line;
    while (std::getline(fin, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::vector<std::string> f = split(line, '|');
        if (f.size() < 4) {
            continue;
        }
        Teacher teacher(f[0], f[1], f[2], f[3]);
        if (f.size() >= 5) {
            for (const std::string& cls : split(f[4], ',')) {
                if (!trim(cls).empty()) {
                    teacher.addClass(trim(cls));
                }
            }
        }
        _teachers.push_back(teacher);
    }
}

void DataStore::loadAdmins()
{
    std::ifstream fin(_dir + "/admins.txt");
    if (!fin.is_open()) {
        return;
    }
    std::string line;
    while (std::getline(fin, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::vector<std::string> f = split(line, '|');
        if (f.size() < 4) {
            continue;
        }
        _admins.emplace_back(f[0], f[1], f[2], f[3]);
    }
}

void DataStore::loadScores()
{
    std::ifstream fin(_dir + "/scores.txt");
    if (!fin.is_open()) {
        return;
    }
    std::string line;
    while (std::getline(fin, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::vector<std::string> f = split(line, '|');
        if (f.size() < 3) {
            continue;
        }
        double score = 0.0;
        if (!toDouble(f[2], score)) {
            continue;   // 非法成绩直接丢弃，保证内存数据干净
        }
        _scores.emplace_back(f[0], f[1], score);
    }
}

void DataStore::saveStudents()
{
    std::ofstream fout(_dir + "/students.txt", std::ios::trunc);
    if (!fout.is_open()) {
        throw DataException("无法写入学生数据文件：" + _dir + "/students.txt");
    }
    fout << "# 学号|姓名|性别|年级|班级|联系方式\n";
    for (const Student& student : _students) {
        fout << student.id() << "|" << student.name() << "|" << student.gender()
             << "|" << student.grade() << "|" << student.className()
             << "|" << student.phone() << "\n";
    }
}

void DataStore::saveScores()
{
    std::ofstream fout(_dir + "/scores.txt", std::ios::trunc);
    if (!fout.is_open()) {
        throw DataException("无法写入成绩数据文件：" + _dir + "/scores.txt");
    }
    fout << "# 学号|课程名|分数\n";
    for (const ScoreRecord& record : _scores) {
        fout << record.studentId() << "|" << record.course() << "|"
             << toFixed(record.score(), 1) << "\n";
    }
}

void DataStore::saveAll()
{
    std::error_code ec;
    std::filesystem::create_directories(_dir, ec);

    saveStudents();
    saveScores();

    // 教师
    {
        std::ofstream fout(_dir + "/teachers.txt", std::ios::trunc);
        fout << "# 工号|姓名|性别|联系方式|班级列表(逗号分隔)\n";
        for (const Teacher& teacher : _teachers) {
            fout << teacher.id() << "|" << teacher.name() << "|" << teacher.gender()
                 << "|" << teacher.phone() << "|";
            for (std::size_t i = 0; i < teacher.classes().size(); ++i) {
                fout << (i == 0 ? "" : ",") << teacher.classes()[i];
            }
            fout << "\n";
        }
    }

    // 管理员
    {
        std::ofstream fout(_dir + "/admins.txt", std::ios::trunc);
        fout << "# 账号|姓名|性别|联系方式\n";
        for (const Admin& admin : _admins) {
            fout << admin.id() << "|" << admin.name() << "|" << admin.gender()
                 << "|" << admin.phone() << "\n";
        }
    }

    // 课程
    {
        std::ofstream fout(_dir + "/courses.txt", std::ios::trunc);
        fout << "# 课程名|学分\n";
        for (const Course& course : _courses) {
            fout << course.name() << "|" << course.credit() << "\n";
        }
    }
}

Student* DataStore::findStudent(const std::string& id)
{
    for (Student& student : _students) {
        if (student.id() == id) {
            return &student;
        }
    }
    return nullptr;
}

Teacher* DataStore::findTeacher(const std::string& id)
{
    for (Teacher& teacher : _teachers) {
        if (teacher.id() == id) {
            return &teacher;
        }
    }
    return nullptr;
}

Admin* DataStore::findAdmin(const std::string& id)
{
    for (Admin& admin : _admins) {
        if (admin.id() == id) {
            return &admin;
        }
    }
    return nullptr;
}

Person* DataStore::findPerson(const std::string& id, const std::string& role)
{
    // 返回基类指针，调用方通过虚函数获得多态行为
    if (role == "student") {
        return findStudent(id);
    }
    if (role == "teacher") {
        return findTeacher(id);
    }
    if (role == "admin") {
        return findAdmin(id);
    }
    return nullptr;
}

std::vector<std::string> DataStore::classNames() const
{
    std::vector<std::string> names;
    for (const Student& student : _students) {
        bool exists = false;
        for (const std::string& name : names) {
            if (name == student.className()) {
                exists = true;
                break;
            }
        }
        if (!exists && !student.className().empty()) {
            names.push_back(student.className());
        }
    }
    std::sort(names.begin(), names.end());
    return names;
}

std::vector<Student*> DataStore::studentsOfClass(const std::string& className)
{
    std::vector<Student*> result;
    for (Student& student : _students) {
        if (student.className() == className) {
            result.push_back(&student);
        }
    }
    return result;
}

std::string DataStore::courseOfIndex(int index) const
{
    if (index >= 0 && index < static_cast<int>(_courses.size())) {
        return _courses[index].name();
    }
    return "";
}

bool DataStore::backupTo(const std::string& backupDir)
{
    std::error_code ec;
    std::filesystem::create_directories(backupDir, ec);
    if (ec) {
        return false;
    }
    // 逐个复制数据文件；日志文件也在备份范围内，方便归档审计
    const char* files[] = {"courses.txt", "students.txt", "teachers.txt",
                           "admins.txt", "scores.txt", "logs.txt", "login.txt"};
    for (const char* name : files) {
        std::string src = _dir + "/" + name;
        std::string dst = backupDir + "/" + name;
        std::ifstream fin(src, std::ios::binary);
        if (!fin.is_open()) {
            continue;   // 文件尚未生成时跳过
        }
        std::ofstream fout(dst, std::ios::binary | std::ios::trunc);
        fout << fin.rdbuf();
    }
    return true;
}

bool DataStore::restoreFrom(const std::string& backupDir)
{
    std::error_code ec;
    if (!std::filesystem::exists(backupDir, ec)) {
        return false;
    }
    const char* files[] = {"courses.txt", "students.txt", "teachers.txt",
                           "admins.txt", "scores.txt"};
    for (const char* name : files) {
        std::string src = backupDir + "/" + name;
        std::ifstream fin(src, std::ios::binary);
        if (!fin.is_open()) {
            continue;
        }
        std::ofstream fout(_dir + "/" + name, std::ios::binary | std::ios::trunc);
        fout << fin.rdbuf();
    }
    loadAll();   // 恢复后重新载入内存，界面刷新即可看到效果
    return true;
}

// ------------------------------------------------------------
// 首次运行时生成示例数据：2 个班级、12 名学生、5 门课程、2 名教师、1 名管理员
// ------------------------------------------------------------
void DataStore::ensureSampleData()
{
    std::error_code ec;
    if (std::filesystem::exists(_dir + "/students.txt", ec)) {
        return;   // 已有数据，不做任何事
    }

    struct SampleStudent { const char* id; const char* name; const char* gender;
                           int grade; const char* className; const char* phone; };
    const SampleStudent samples[] = {
        {"2025001", "张伟", "男", 2025, "计科2501", "13800000001"},
        {"2025002", "李静", "女", 2025, "计科2501", "13800000002"},
        {"2025003", "王强", "男", 2025, "计科2501", "13800000003"},
        {"2025004", "赵敏", "女", 2025, "计科2501", "13800000004"},
        {"2025005", "陈晨", "男", 2025, "计科2501", "13800000005"},
        {"2025006", "刘洋", "女", 2025, "计科2501", "13800000006"},
        {"2025007", "孙悦", "女", 2025, "计科2502", "13800000007"},
        {"2025008", "周涛", "男", 2025, "计科2502", "13800000008"},
        {"2025009", "吴迪", "男", 2025, "计科2502", "13800000009"},
        {"2025010", "郑爽", "女", 2025, "计科2502", "13800000010"},
        {"2025011", "冯磊", "男", 2025, "计科2502", "13800000011"},
        {"2025012", "何雨", "女", 2025, "计科2502", "13800000012"},
    };

    {
        std::ofstream fout(_dir + "/courses.txt", std::ios::trunc);
        fout << "# 课程名|学分\n"
             << "高等数学|5\n"
             << "大学英语|4\n"
             << "程序设计基础|4\n"
             << "数据结构|4\n"
             << "大学物理|3\n";
    }
    {
        std::ofstream fout(_dir + "/students.txt", std::ios::trunc);
        fout << "# 学号|姓名|性别|年级|班级|联系方式\n";
        for (const SampleStudent& s : samples) {
            fout << s.id << "|" << s.name << "|" << s.gender << "|" << s.grade
                 << "|" << s.className << "|" << s.phone << "\n";
        }
    }
    {
        std::ofstream fout(_dir + "/teachers.txt", std::ios::trunc);
        fout << "# 工号|姓名|性别|联系方式|班级列表\n"
             << "T1001|李明|男|13900000001|计科2501\n"
             << "T1002|王芳|女|13900000002|计科2502\n";
    }
    {
        std::ofstream fout(_dir + "/admins.txt", std::ios::trunc);
        fout << "# 账号|姓名|性别|联系方式\n"
             << "admin|系统管理员|男|13700000000\n";
    }
    {
        // 初始账号：学生/教师密码 123456，管理员密码 admin123
        std::ofstream fout(_dir + "/accounts.txt", std::ios::trunc);
        fout << "# 账号|密码|角色(student/teacher/admin)|是否启用(1/0)\n";
        for (const SampleStudent& s : samples) {
            fout << s.id << "|123456|student|1\n";
        }
        fout << "T1001|123456|teacher|1\n"
             << "T1002|123456|teacher|1\n"
             << "admin|admin123|admin|1\n";
    }
    {
        // 用公式生成一批有区分度的示例成绩，避免随机数导致每次运行结果不同
        const char* courses[] = {"高等数学", "大学英语", "程序设计基础", "数据结构", "大学物理"};
        std::ofstream fout(_dir + "/scores.txt", std::ios::trunc);
        fout << "# 学号|课程名|分数\n";
        int index = 0;
        for (const SampleStudent& s : samples) {
            for (int c = 0; c < 5; ++c) {
                // 基础分随学生序号变化，再按课程错开，落在 55~97 区间
                double score = 58.0 + ((index * 7 + c * 11) % 40);
                fout << s.id << "|" << courses[c] << "|" << toFixed(score, 1) << "\n";
            }
            ++index;
        }
    }
}

} // namespace ssm
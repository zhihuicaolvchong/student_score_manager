// 数据存储部分
#include "core/DataStore.h"

#include "core/Util.h"

#include "core/Exception.h"

#include <fstream>

#include <algorithm>

#include <iostream>

#include <sstream>

using namespace std;

// 判断文本数据文件是否存在：尝试以读方式打开即可

static bool fileExists(const string& path)  //静态辅助函数，尝试读打开文件，判断数据文件是否存在

{

    ifstream fin(path.c_str());

    return fin.is_open();

}

DataStore::DataStore(const string& dir)

    : _dir(dir), _scoreDir("E:/student_score_manager")  //构造初始化列表绑定目录，并关联日志管理器

{

    // 让日志管理器也使用同一个数据目录

    _log.setFiles(_dir + "/logs.txt", _dir + "/login.txt");

}

// 各实体内存列表的读取，提供可修改与只读两种重载函数

vector<Student>& DataStore::students() { return _students; }

const vector<Student>& DataStore::students() const { return _students; }  //函数重载，同一容器提供可修改版本与只读 const 版本访问器

vector<Teacher>& DataStore::teachers() { return _teachers; }

const vector<Teacher>& DataStore::teachers() const { return _teachers; }

vector<Admin>& DataStore::admins() { return _admins; }

const vector<Admin>& DataStore::admins() const { return _admins; }

vector<Course>& DataStore::courses() { return _courses; }

const vector<Course>& DataStore::courses() const { return _courses; }

vector<ScoreRecord>& DataStore::scores() { return _scores; }

const vector<ScoreRecord>& DataStore::scores() const { return _scores; }

LogManager& DataStore::log() { return _log; }

// 数据目录路径

const string& DataStore::dir() const { return _dir; }

// 清空内存中的各集合，便于重新加载
void DataStore::resetContainers()

{

    _students.clear();

    _teachers.clear();

    _admins.clear();

    _courses.clear();

    _scores.clear();

}

// 依次加载课程、学生、教师、管理员与成绩
void DataStore::loadAll()

{

    resetContainers();

    // 首次运行由下面的示例数据初始化文件

    ensureSampleData();   // 首次运行写出一份示例数据，保证程序打开就能登录
    loadCourses();

    loadStudents();

    loadTeachers();

    loadAdmins();

    loadScores();

    _log.load();

}

// 从 courses.txt 读取课程信息
void DataStore::loadCourses()

{

    ifstream fin(_dir + "/courses.txt");

    if (!fin.is_open()) {

        throw DataException("无法打开课程数据文件：" + _dir + "/courses.txt");

    }

    string line;

    while (getline(fin, line)) {

        line = trim(line);

        if (line.empty() || line[0] == '#') {

            continue;

        }

        vector<string> fields = split(line, '|');

        if (fields.size() < 2) {

            continue;

        }

        double credit = 0.0;

        if (!toDouble(fields[1], credit)) {

            continue;

        }

        _courses.push_back(Course(fields[0], credit));

    }

}

// 从 students.txt 读取学生档案
void DataStore::loadStudents()

{

    ifstream fin(_dir + "/students.txt");

    if (!fin.is_open()) {

        throw DataException("无法打开学生数据文件：" + _dir + "/students.txt");

    }

    string line;

    while (getline(fin, line)) {

        line = trim(line);

        if (line.empty() || line[0] == '#') {

            continue;

        }

        vector<string> f = split(line, '|');

        if (f.size() < 6) {

            continue;

        }

        int grade = 0;

        istringstream issGrade(f[3]);  //字符串流把年级字段转为整数；异常时按 0 处理不让整体加载失败

        if (!(issGrade >> grade)) {

            grade = 0;   // 年级字段异常时按 0 处理

        }

        _students.push_back(Student(f[0], f[1], f[2], grade, f[4], f[5]));

    }

    sort(_students.begin(), _students.end());//标准库 sort 配合 Person::operator对学生按学号排序

}

// 从 teachers.txt 读取教师文件
void DataStore::loadTeachers()

{

    ifstream fin(_dir + "/teachers.txt");

    if (!fin.is_open()) {

        return;   // 教师文件缺失则可以允许后续由管理员添加

    }

    string line;

    while (getline(fin, line)) {

        line = trim(line);

        if (line.empty() || line[0] == '#') {

            continue;

        }

        vector<string> f = split(line, '|');

        if (f.size() < 4) {

            continue;

        }

        Teacher teacher(f[0], f[1], f[2], f[3]);

        if (f.size() >= 5) {

            for (const string& cls : split(f[4], ',')) {  //嵌套切分，逗号拆分教师所辖班级，trim 去空后加入

                if (!trim(cls).empty()) {

                    teacher.addClass(trim(cls));

                }

            }

        }

        _teachers.push_back(teacher);

    }

}

// 从 admins.txt 读取管理员
void DataStore::loadAdmins()

{

    ifstream fin(_dir + "/admins.txt");

    if (!fin.is_open()) {

        return;

    }

    string line;

    while (getline(fin, line)) {

        line = trim(line);

        if (line.empty() || line[0] == '#') {

            continue;

        }

        vector<string> f = split(line, '|');

        if (f.size() < 4) {

            continue;

        }

        _admins.push_back(Admin(f[0], f[1], f[2], f[3]));

    }

}

// 从 scores.txt 读取成绩记录
void DataStore::loadScores()

{

    ifstream fin(_scoreDir + "/scores.txt");

    if (!fin.is_open()) {

        return;

    }

    string line;

    while (getline(fin, line)) {

        line = trim(line);

        if (line.empty() || line[0] == '#') {

            continue;

        }

        vector<string> f = split(line, '|');

        if (f.size() < 3) {

            continue;

        }

        double score = 0.0;

        if (!toDouble(f[2], score)) {

            continue;

        }

        _scores.push_back(ScoreRecord(f[0], f[1], score));

    }

}

// 把学生档案写回 students.txt
void DataStore::saveStudents()

{

    ofstream fout(_dir + "/students.txt", ios::trunc);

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

// 把成绩写回 scores.txt
void DataStore::saveScores()

{

    ofstream fout(_scoreDir + "/scores.txt", ios::trunc);

    if (!fout.is_open()) {

        throw DataException("无法写入成绩数据文件：" + _scoreDir + "/scores.txt");

    }

    fout << "# 学号|课程名|分数\n";

    for (const ScoreRecord& record : _scores) {

        fout << record.studentId() << "|" << record.course() << "|"

             << toFixed(record.score(), 1) << "\n";

    }

}

// 删除指定学生及其全部成绩记录
bool DataStore::removeStudentCascade(const string& id)

{

    // 先删除该学生的全部成绩记录
    vector<ScoreRecord>& scores = _scores;

    for (vector<ScoreRecord>::iterator it = scores.begin(); it != scores.end();) {

        if (it->studentId() == id) {

            it = scores.erase(it);

        } else {

            ++it;

        }

    }

    saveScores();

    // 再删除学生档案

    bool found = false;

    for (vector<Student>::iterator it = _students.begin(); it != _students.end(); ++it) {

        if (it->id() == id) {

            _students.erase(it);

            found = true;

            break;

        }

    }

    if (found) {

        saveStudents();

    }

    return found;

}

// 把教师、管理员、课程、学生与成绩写回文件
void DataStore::saveAll()

{

    saveStudents();

    saveScores();

    // 教师

    {

        ofstream fout(_dir + "/teachers.txt", ios::trunc);

        fout << "# 工号|姓名|性别|联系方式|班级列表(逗号分隔)\n";

        for (const Teacher& teacher : _teachers) {

            fout << teacher.id() << "|" << teacher.name() << "|" << teacher.gender()

                 << "|" << teacher.phone() << "|";

            for (int i = 0; i < teacher.classes().size(); ++i) {

                fout << (i == 0 ? "" : ",") << teacher.classes()[i];

            }

            fout << "\n";

        }

    }

    // 管理员

    {

        ofstream fout(_dir + "/admins.txt", ios::trunc);

        fout << "# 账号|姓名|性别|联系方式\n";

        for (const Admin& admin : _admins) {

            fout << admin.id() << "|" << admin.name() << "|" << admin.gender()

                 << "|" << admin.phone() << "\n";

        }

    }

    // 课程

    {

        ofstream fout(_dir + "/courses.txt", ios::trunc);

        fout << "# 课程名|学分\n";

        for (const Course& course : _courses) {

            fout << course.name() << "|" << course.credit() << "\n";

        }

    }

}

Student* DataStore::findStudent(const string& id)

{

    for (Student& student : _students) {

        if (student.id() == id) {

            return &student;

        }

    }

    return nullptr;

}

Teacher* DataStore::findTeacher(const string& id)

{

    for (Teacher& teacher : _teachers) {

        if (teacher.id() == id) {

            return &teacher;

        }

    }

    return nullptr;

}

Admin* DataStore::findAdmin(const string& id)

{

    for (Admin& admin : _admins) {

        if (admin.id() == id) {

            return &admin;

        }

    }

    return nullptr;

}

Person* DataStore::findPerson(const string& id, const string& role)  //按角色返回基类 Person*，统一接口，外部靠虚函数实现多态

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

// 汇总、去重并排序所有班级名
vector<string> DataStore::classNames() const

{

    vector<string> names;

    for (const Student& student : _students) {

        bool exists = false;

        for (const string& name : names) {

            if (name == student.className()) {

                exists = true;

                break;

            }

        }

        if (!exists && !student.className().empty()) {

            names.push_back(student.className());

        }

    }

    sort(names.begin(), names.end());  //双重循环去重收集班级名，再用 sort 排序

    return names;

}

// 返回指定班级的全部学生指针
vector<Student*> DataStore::studentsOfClass(const string& className)

{

    vector<Student*> result;

    for (Student& student : _students) {

        if (student.className() == className) {

            result.push_back(&student);  //筛选收集同班级学生指针，返回指针向量

        }

    }

    return result;

}

// 按序号取课程名
string DataStore::courseOfIndex(int index) const

{

    if (index >= 0 && index < (int)(_courses.size())) {

        return _courses[index].name();

    }

    return "";

}

// 把数据文件复制到备份目录
bool DataStore::backupTo(const string& backupDir)

{

    // 逐个复制数据文件；日志文件也在备份范围内，方便归档审计

    const char* files[] = {"courses.txt", "students.txt", "teachers.txt",

                           "admins.txt", "scores.txt", "logs.txt", "login.txt"};

    for (const char* name : files) {

        string srcDir = (string(name) == "scores.txt") ? _scoreDir : _dir;

        string src = srcDir + "/" + name;

        string dst = backupDir + "/" + name;

        ifstream fin(src, ios::binary);

        if (!fin.is_open()) {

            continue;   // 文件尚未生成时跳过

        }

        ofstream fout(dst, ios::binary);

        fout << fin.rdbuf();  //二进制文件流 rdbuf 整文件复制；数组遍历文件清单

    }

    return true;

}

// 从备份目录恢复数据
bool DataStore::restoreFrom(const string& backupDir)

{

    // 用学生数据文件是否能打开，判断备份目录是否有效

    if (!fileExists(backupDir + "/students.txt")) {

        return false;

    }

    const char* files[] = {"courses.txt", "students.txt", "teachers.txt",

                           "admins.txt", "scores.txt"};

    for (const char* name : files) {

        string src = backupDir + "/" + name;

        ifstream fin(src, ios::binary);

        if (!fin.is_open()) {

            continue;

        }

        string dstDir = (string(name) == "scores.txt") ? _scoreDir : _dir;

        ofstream fout(dstDir + "/" + name, ios::binary | ios::trunc);

        fout << fin.rdbuf();

    }

    loadAll();   // 恢复后重新载入内存，界面刷新即可看到效果  //备份恢复，文件复制完成后重新载入内存，界面刷新即可见

    return true;

}

// 首次运行时生成示例数据：2 个班级、12 名学生、5 门课程、2 名教师、1 名管理员

void DataStore::ensureSampleData()

{

    // 已有学生数据文件则直接返回，不重复生成

    if (fileExists(_dir + "/students.txt")) {

        return;

    }

    struct SampleStudent { const char* id; const char* name; const char* gender;  //结构体数组保存示例档案；用公式生成成绩，避免随机数导致结果不稳定

                           int grade; const char* className; const char* phone; };

    const SampleStudent samples[] = {

        {"2025001", "A", "男", 2025, "专业0001", "13800000001"},

        {"2025002", "B", "女", 2025, "专业0001", "13800000002"},

        {"2025003", "C", "男", 2025, "专业0001", "13800000003"},

        {"2025004", "D", "女", 2025, "专业0001", "13800000004"},

        {"2025005", "E", "男", 2025, "专业0001", "13800000005"},

        {"2025006", "F", "女", 2025, "专业0001", "13800000006"},

        {"2025007", "G", "女", 2025, "专业0002", "13800000007"},

        {"2025008", "H", "男", 2025, "专业0002", "13800000008"},

        {"2025009", "I", "男", 2025, "专业0002", "13800000009"},

        {"2025010", "J", "女", 2025, "专业0002", "13800000010"},

        {"2025011", "K", "男", 2025, "专业0002", "13800000011"},

        {"2025012", "L", "女", 2025, "专业0002", "13800000012"},

    };

    {

        ofstream fout(_dir + "/courses.txt", ios::trunc);

        fout << "# 课程名|学分\n"

             << "离散数学|5\n"

             << "科技英语|4\n"

             << "面向对象程序设计|4\n"

             << "数据结构|4\n"

             << "大学物理|3\n";

    }

    {

        ofstream fout(_dir + "/students.txt", ios::trunc);

        fout << "# 学号|姓名|性别|年级|班级|联系方式\n";

        for (const SampleStudent& s : samples) {

            fout << s.id << "|" << s.name << "|" << s.gender << "|" << s.grade

                 << "|" << s.className << "|" << s.phone << "\n";

        }

    }

    {

        ofstream fout(_dir + "/teachers.txt", ios::trunc);

        fout << "# 工号|姓名|性别|联系方式|班级列表\n"

             << "T1001|教师1|男|13900000001|专业0001\n"

             << "T1002|教师2|女|13900000002|专业0002\n";

    }

    {

        ofstream fout(_dir + "/admins.txt", ios::trunc);

        fout << "# 账号|姓名|性别|联系方式\n"

             << "admin|系统管理员|男|13700000000\n";

    }

    {

        // 初始账号：学生/教师密码 123456，管理员密码 admin123

        ofstream fout(_dir + "/accounts.txt", ios::trunc);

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

        const char* courses[] = {"离散数学", "科技英语", "面向对象程序设计", "数据结构", "大学物理"};

        ofstream fout(_scoreDir + "/scores.txt", ios::trunc);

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

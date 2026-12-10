// ============================================================
// DataStore.h —— 数据仓储层（所有实体的内存容器 + 文件持久化 + 备份恢复）
// 对应教材：第3章 类与对象（组合关系、复制构造）、第5章 文件流、第9章 异常处理
// 设计要点：DataStore 组合了学生、教师、管理员、课程、成绩、日志等对象集合；
//          所有读写文件的操作集中在此，界面层与业务层都不直接碰文件
// ============================================================
#ifndef DATASTORE_H
#define DATASTORE_H

#include "core/Person.h"
#include "core/Score.h"
#include "core/LogManager.h"

#include <string>
#include <vector>

namespace ssm {

class DataStore
{
public:
    explicit DataStore(const std::string& dir);

    // ---- 生命周期 ----
    void loadAll();        // 从 data 目录读取全部数据（文件不存在时自动生成示例数据）
    void saveAll();        // 把内存中的数据写回文件
    void saveScores();     // 只保存成绩
    void saveStudents();   // 只保存学生

    // ---- 数据访问 ----
    std::vector<Student>& students() { return _students; }
    const std::vector<Student>& students() const { return _students; }
    std::vector<Teacher>& teachers() { return _teachers; }
    const std::vector<Teacher>& teachers() const { return _teachers; }
    std::vector<Admin>& admins() { return _admins; }
    std::vector<Course>& courses() { return _courses; }
    const std::vector<Course>& courses() const { return _courses; }
    std::vector<ScoreRecord>& scores() { return _scores; }
    const std::vector<ScoreRecord>& scores() const { return _scores; }
    LogManager& log() { return _log; }

    const std::string& dir() const { return _dir; }

    // ---- 查询辅助 ----
    Student* findStudent(const std::string& id);
    Teacher* findTeacher(const std::string& id);
    Admin* findAdmin(const std::string& id);
    Person* findPerson(const std::string& id, const std::string& role);

    std::vector<std::string> classNames() const;                       // 所有班级名（去重排序）
    std::vector<Student*> studentsOfClass(const std::string& className); // 某班全部学生
    std::string courseOfIndex(int index) const;                        // 按序号取课程名

    // ---- 备份与恢复 ----
    bool backupTo(const std::string& backupDir);      // 把 data 目录复制到备份目录
    bool restoreFrom(const std::string& backupDir);   // 从备份目录恢复数据

private:
    void loadCourses();
    void loadStudents();
    void loadTeachers();
    void loadAdmins();
    void loadScores();
    void ensureSampleData();                          // 首次运行生成示例数据
    void resetContainers();

    std::string _dir;                  // 数据目录，例如 <可执行文件目录>/data
    std::vector<Student> _students;
    std::vector<Teacher> _teachers;
    std::vector<Admin> _admins;
    std::vector<Course> _courses;
    std::vector<ScoreRecord> _scores;
    LogManager _log;
};

} // namespace ssm

#endif // DATASTORE_H
// ScoreManager.h —— 成绩管理、排名、统计、导入导出

// 设计要点：所有业务规则（0~100 校验、排名规则、及格率）集中在此类，

//          界面只负责收集输入与展示结果，便于单独测试

#ifndef SCOREMANAGER_H

#define SCOREMANAGER_H

#include "core/Score.h"

#include <string>

#include <vector>

#include <utility>

using namespace std;

class DataStore;

// 单科统计结果

struct CourseStat

{

    string course;

    double average = 0.0;

    double highest = 0.0;

    double lowest = 0.0;

    int count = 0;        // 有成绩的人数

    int passCount = 0;    // 及格人数

    int failCount = 0;    // 不及格人数

    double passRate = 0.0; // 及格率（百分比）

};

// 排名条目

struct RankItem

{

    string id;

    string name;

    double value = 0.0;   // 排序依据：总分 / 平均分 / 单科分数

    int rank = 0;         // 名次，同分同名次

};

// 批量导入结果

struct ImportResult

{

    int success = 0;

    int failed = 0;

    vector<string> errors;   // 每条失败记录的原因

};

class ScoreManager

{

public:

    // 构造函数：绑定数据仓库
    ScoreManager(DataStore& store);

    // 成绩录入与修改

    // 成绩非法（越界、非数字）抛 ScoreException；学号/课程不存在抛 DataException

    void setScore(const string& studentId, const string& course, double score);

    // 查找某学生某课程的成绩记录指针
    const ScoreRecord* findRecord(const string& studentId,

                                  const string& course) const;

    // 返回某学生的全部成绩记录
    vector<ScoreRecord> recordsOf(const string& studentId) const;

    // 个人学业指标：总分、平均分、学分加权绩点、及格门数

    double totalOf(const string& studentId) const;

    double averageOf(const string& studentId) const;

    double gpaOf(const string& studentId) const;

    int passedCourseCount(const string& studentId) const;

    // 排名

    // sortMode: "total" 总分 / "average" 平均分 / "course" 指定单科

    vector<RankItem> classRanking(const string& className,

                                       const string& sortMode = "total",

                                       const string& course = "",

                                       bool descending = true) const;

    // 返回某学生在其班级中的名次（1 开始）；无数据返回 0

    int rankInClass(const string& studentId,

                    const string& course = "") const;

    // 班级统计

    vector<CourseStat> classStats(const string& className) const;

    // 分数段人数统计：{"90~100","80~89","70~79","60~69","0~59"}

    vector<pair<string, int>> scoreSegments(const string& className,

                                             const string& course) const;

    // 等级人数统计：{"优秀","良好","中等","及格","不及格"}

    vector<pair<string, int>> gradeLevels(const string& className,

                                           const string& course) const;

    // 批量导入 / 报表导出（返回写入的记录条数，-1 表示失败）

    ImportResult importFromFile(const string& filePath,

                                const string& defaultCourse = "");

    // 导出学生名单
    int exportClassInfo(const string& className, const string& filePath) const;

    // 导出全科成绩单
    int exportScoreSheet(const string& className, const string& filePath) const;

    // 导出排名表
    int exportRanking(const string& className, const string& filePath,

                      const string& sortMode = "total",

                      const string& course = "",

                      bool descending = true) const;

    // 导出统计报表
    int exportStatistics(const string& className, const string& filePath) const;

    // 导出个人成绩报表
    int exportStudentReport(const string& studentId,

                            const string& filePath) const;

private:

    // 查询某门课程的学分
    double creditOf(const string& course) const;   // 课程学分

    // 判断指定学生是否属于该班级
    bool classContains(const string& className,

                       const string& studentId) const;

    DataStore& _store;

};

#endif // SCOREMANAGER_H

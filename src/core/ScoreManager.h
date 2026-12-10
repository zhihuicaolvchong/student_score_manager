// ============================================================
// ScoreManager.h —— 成绩管理、排名、统计、导入导出
// 对应教材：第3章 组合类与封装、第4章 运算符重载（排序比较）、
//          第5章 文件流与格式控制、第8章 STL（vector/map/sort）、第9章 异常
// 设计要点：所有业务规则（0~100 校验、排名规则、及格率）集中在此类，
//          界面只负责收集输入与展示结果，便于单独测试
// ============================================================
#ifndef SCOREMANAGER_H
#define SCOREMANAGER_H

#include "core/Score.h"

#include <string>
#include <vector>
#include <map>

namespace ssm {

class DataStore;

// 单科统计结果
struct CourseStat
{
    std::string course;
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
    std::string id;
    std::string name;
    double value = 0.0;   // 排序依据：总分 / 平均分 / 单科分数
    int rank = 0;         // 名次，同分同名次
};

// 批量导入结果
struct ImportResult
{
    int success = 0;
    int failed = 0;
    std::vector<std::string> errors;   // 每条失败记录的原因
};

class ScoreManager
{
public:
    explicit ScoreManager(DataStore& store);

    // ---- 成绩录入与修改 ----
    // 成绩非法（越界、非数字）抛 ScoreException；学号/课程不存在抛 DataException
    void setScore(const std::string& studentId, const std::string& course, double score);

    const ScoreRecord* findRecord(const std::string& studentId,
                                  const std::string& course) const;
    std::vector<ScoreRecord> recordsOf(const std::string& studentId) const;

    // ---- 个人学业数据 ----
    double totalOf(const std::string& studentId) const;
    double averageOf(const std::string& studentId) const;
    double gpaOf(const std::string& studentId) const;      // 学分加权绩点
    int passedCourseCount(const std::string& studentId) const;

    // ---- 排名 ----
    // sortMode: "total" 总分 / "average" 平均分 / "course" 指定单科
    std::vector<RankItem> classRanking(const std::string& className,
                                       const std::string& sortMode = "total",
                                       const std::string& course = "",
                                       bool descending = true) const;

    // 返回某学生在其班级中的名次（1 开始）；无数据返回 0
    int rankInClass(const std::string& studentId,
                    const std::string& course = "") const;

    // ---- 班级统计 ----
    std::vector<CourseStat> classStats(const std::string& className) const;

    // 分数段人数统计：{"90~100","80~89","70~79","60~69","0~59"}
    std::map<std::string, int> scoreSegments(const std::string& className,
                                             const std::string& course) const;

    // 等级人数统计：{"优秀","良好","中等","及格","不及格"}
    std::map<std::string, int> gradeLevels(const std::string& className,
                                           const std::string& course) const;

    // ---- 批量导入 / 报表导出（返回写入的记录条数，-1 表示失败）----
    ImportResult importFromFile(const std::string& filePath,
                                const std::string& defaultCourse = "");
    int exportClassInfo(const std::string& className, const std::string& filePath) const;
    int exportScoreSheet(const std::string& className, const std::string& filePath) const;
    int exportRanking(const std::string& className, const std::string& filePath,
                      const std::string& sortMode = "total",
                      const std::string& course = "",
                      bool descending = true) const;
    int exportStatistics(const std::string& className, const std::string& filePath) const;
    int exportStudentReport(const std::string& studentId,
                            const std::string& filePath) const;

private:
    double creditOf(const std::string& course) const;   // 课程学分
    bool classContains(const std::string& className,
                       const std::string& studentId) const;

    DataStore& _store;
};

} // namespace ssm

#endif // SCOREMANAGER_H
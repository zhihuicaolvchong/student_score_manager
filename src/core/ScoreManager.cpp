// 成绩管理业务实现

#include "core/ScoreManager.h"

#include "core/DataStore.h"

#include "core/Util.h"

#include "core/Exception.h"

#include <fstream>

#include <algorithm>

#include <cmath>

using namespace std;

// 排名条目的比较器：

// 先按数值排序；数值相同时按学号升序，保证每次刷新结果稳定

class RankItemComparator

{

public:

    RankItemComparator(bool descending) : _descending(descending) {}  //重载 operator() 作为 sort 比较器，支持升降序与同分排序

    bool operator()(const RankItem& a, const RankItem& b) const

    {

        if (fabs(a.value - b.value) > 1e-6) {

            return _descending ? (a.value > b.value) : (a.value < b.value);

        }

        return a.id < b.id;

    }

private:

    bool _descending;

};

// 构造函数并且绑定数据仓库
ScoreManager::ScoreManager(DataStore& store)

    : _store(store)  //引用成员绑定数据仓库

{

}

// 查询某门课程的学分
double ScoreManager::creditOf(const string& course) const

{

    for (const Course& item : _store.courses()) {

        if (item.name() == course) {

            return item.credit();

        }

    }

    return 1.0;   // 未登记的课程按 1 学分处理，避免除零  //遍历查找课程学分；缺省按 1 学分，避免后续加权除零

}

// 判断指定学生是否属于该班级
bool ScoreManager::classContains(const string& className,

                                 const string& studentId) const

{

    for (const Student& student : _store.students()) {

        if (student.id() == studentId) {

            return student.className() == className;

        }

    }

    return false;

}

// 成绩录入和修改

void ScoreManager::setScore(const string& studentId,

                            const string& course, double score)

{

    if (!ScoreRecord::isValidScore(score)) {  //录入前分层校验，成绩合法性、学生存在、课程登记，不合法抛异常

        // 业务规则：成绩必须落在 0~100，非法数据会被拦截

        throw ScoreException("成绩 " + toFixed(score, 1) + " 不合法，必须在 0~100 之间");

    }

    if (_store.findStudent(studentId) == nullptr) {

        throw DataException("学号 " + studentId + " 对应的学生不存在");

    }

    bool courseExists = false;

    for (const Course& item : _store.courses()) {

        if (item.name() == course) {

            courseExists = true;

            break;

        }

    }

    if (!courseExists) {

        throw DataException("课程 " + course + " 未在课程表中登记");

    }

    for (ScoreRecord& record : _store.scores()) {

        if (record.studentId() == studentId && record.course() == course) {

            double oldScore = record.score();

            record.setScore(score);           // 已存在则视为“修改成绩”

            _store.saveScores();

            _store.log().add(studentId, "教师", "修改成绩",

                             course + "：" + toFixed(oldScore, 1) + " -> " + toFixed(score, 1));

            return;

        }

    }

    // 不存在则新增一条成绩记录

    _store.scores().push_back(ScoreRecord(studentId, course, score));

    _store.saveScores();

    _store.log().add(studentId, "教师", "录入成绩",

                     course + "：" + toFixed(score, 1));

}

// 查找某学生某课程的成绩记录指针
const ScoreRecord* ScoreManager::findRecord(const string& studentId,  //查找成绩记录指针，未找到返回 nullptr

                                           const string& course) const

{

    for (const ScoreRecord& record : _store.scores()) {

        if (record.studentId() == studentId && record.course() == course) {

            return &record;

        }

    }

    return nullptr;

}

// 返回某学生的全部成绩记录
vector<ScoreRecord> ScoreManager::recordsOf(const string& studentId) const

{

    vector<ScoreRecord> result;

    // 按课程表登记的顺序逐条取回成绩，界面显示整齐，无需额外排序

    for (const Course& course : _store.courses()) {

        const ScoreRecord* record = findRecord(studentId, course.name());

        if (record != nullptr) {

            result.push_back(*record);

        }

    }

    return result;

}

// 个人学业指标，总分、平均分、学分加权绩点、及格门数

double ScoreManager::totalOf(const string& studentId) const

{

    double total = 0.0;

    for (const ScoreRecord& record : _store.scores()) {

        if (record.studentId() == studentId) {

            total += record.score();

        }

    }

    return total;

}

double ScoreManager::averageOf(const string& studentId) const

{

    double total = 0.0;

    int count = 0;

    for (const ScoreRecord& record : _store.scores()) {

        if (record.studentId() == studentId) {

            total += record.score();

            ++count;

        }

    }

    return (count == 0) ? 0.0 : total / count;   // 防止除零  //统计聚合，累加求和并计数，空集合作除零保护

}

double ScoreManager::gpaOf(const string& studentId) const

{

    double weighted = 0.0;   //求和绩点 × 学分

    double credits = 0.0;    //求和学分

    for (const ScoreRecord& record : _store.scores()) {

        if (record.studentId() == studentId) {

            double credit = creditOf(record.course());

            weighted += record.gradePoint() * credit;

            credits += credit;

        }

    }

    return (credits == 0.0) ? 0.0 : weighted / credits;

}

int ScoreManager::passedCourseCount(const string& studentId) const

{

    int count = 0;

    for (const ScoreRecord& record : _store.scores()) {

        if (record.studentId() == studentId && record.passed()) {

            ++count;

        }

    }

    return count;

}

// 进行成绩排名

vector<RankItem> ScoreManager::classRanking(const string& className,

                                                const string& sortMode,

                                                const string& course,

                                                bool descending) const

{

    vector<RankItem> items;

    for (const Student& student : _store.students()) {

        if (student.className() != className) {

            continue;

        }

        RankItem item;

        item.id = student.id();

        item.name = student.name();

        if (sortMode == "course") {

            const ScoreRecord* record = findRecord(student.id(), course);

            if (record == nullptr) {

                continue;            // 该科没有成绩的学生不参与排名

            }

            item.value = record->score();

        } else if (sortMode == "average") {

            item.value = averageOf(student.id());

        } else {

            item.value = totalOf(student.id());

        }

        items.push_back(item);

    }

    // 排序：分数相同时按学号升序，保证每次刷新结果稳定

    sort(items.begin(), items.end(), RankItemComparator(descending));  //标准库 sort 排名；同分同名次，下一名次顺延

    //排名时同分同名次，下一名次顺延

    for (int i = 0; i < items.size(); ++i) {

        if (i > 0 && fabs(items[i].value - items[i - 1].value) < 1e-6) {

            items[i].rank = items[i - 1].rank;

        } else {

            items[i].rank = (int)(i) + 1;

        }

    }

    return items;

}

// 返回学生在班级中的名次
int ScoreManager::rankInClass(const string& studentId,

                              const string& course) const

{

    string className;

    for (const Student& student : _store.students()) {

        if (student.id() == studentId) {

            className = student.className();

            break;

        }

    }

    if (className.empty()) {

        return 0;

    }

    // 单科排名按该科分数降序；否则按总分降序

    vector<RankItem> items = course.empty()

        ? classRanking(className, "total", "", true)

        : classRanking(className, "course", course, true);

    for (const RankItem& item : items) {

        if (item.id == studentId) {

            return item.rank;

        }

    }

    return 0;

}

// 班级统计

vector<CourseStat> ScoreManager::classStats(const string& className) const

{

    vector<CourseStat> stats;

    for (const Course& course : _store.courses()) {

        CourseStat stat;

        stat.course = course.name();

        double sum = 0.0;

        for (const ScoreRecord& record : _store.scores()) {

            if (record.course() != course.name()) {

                continue;

            }

            if (!classContains(className, record.studentId())) {

                continue;

            }

            double score = record.score();

            if (stat.count == 0) {

                stat.highest = score;

                stat.lowest = score;

            } else {

                stat.highest = max(stat.highest, score);  //分组统计，用 max/min 更新最高最低分，同时累加及格与不及格人数

                stat.lowest = min(stat.lowest, score);

            }

            sum += score;

            ++stat.count;

            if (record.passed()) {

                ++stat.passCount;

            } else {

                ++stat.failCount;

            }

        }

        if (stat.count > 0) {

            stat.average = sum / stat.count;

            stat.passRate = 100.0 * stat.passCount / stat.count;

        }

        stats.push_back(stat);

    }

    return stats;

}

// 统计分数段人数分布（90~100 … 0~59）
vector<pair<string, int>> ScoreManager::scoreSegments(const string& className,

                                                       const string& course) const

{

    const char* labels[] = {"90~100", "80~89", "70~79", "60~69", "0~59"};

    int counts[5] = {0, 0, 0, 0, 0};

    for (const ScoreRecord& record : _store.scores()) {

        if (record.course() != course) {

            continue;

        }

        if (!classContains(className, record.studentId())) {

            continue;

        }

        double score = record.score();

        int index;

        if (score >= 90) {

            index = 0;

        } else if (score >= 80) {

            index = 1;

        } else if (score >= 70) {

            index = 2;

        } else if (score >= 60) {

            index = 3;

        } else {

            index = 4;

        }

        ++counts[index];

    }

    vector<pair<string, int>> result;

    for (int i = 0; i < 5; ++i) {

        result.push_back(pair<string, int>(labels[i], counts[i]));  //pair 保存分数段标签与人数，分支判定区间下标

    }

    return result;

}

// 统计等级分布（优秀/良好/中等/及格/不及格）
vector<pair<string, int>> ScoreManager::gradeLevels(const string& className,

                                                     const string& course) const

{

    const char* labels[] = {"优秀", "良好", "中等", "及格", "不及格"};

    int counts[5] = {0, 0, 0, 0, 0};

    for (const ScoreRecord& record : _store.scores()) {

        if (record.course() != course) {

            continue;

        }

        if (!classContains(className, record.studentId())) {

            continue;

        }

        double score = record.score();

        int index;

        if (score >= 90) {

            index = 0;

        } else if (score >= 80) {

            index = 1;

        } else if (score >= 70) {

            index = 2;

        } else if (score >= 60) {

            index = 3;

        } else {

            index = 4;

        }

        ++counts[index];

    }

    vector<pair<string, int>> result;

    for (int i = 0; i < 5; ++i) {

        result.push_back(pair<string, int>(labels[i], counts[i]));

    }

    return result;

}

// 批量导入

// 支持三种分隔写法： 学号 课程 分数 / 学号,课程,分数 / 学号|课程|分数

// 也支持只给两列（学号 分数），此时使用 defaultCourse 作为课程名

ImportResult ScoreManager::importFromFile(const string& filePath,

                                          const string& defaultCourse)

{

    ImportResult result;

    ifstream fin(filePath);

    if (!fin.is_open()) {

        throw DataException("无法打开导入文件：" + filePath);

    }

    string line;

    int lineNo = 0;

    while (getline(fin, line)) {

        ++lineNo;

        line = trim(line);

        if (line.empty() || line[0] == '#') {

            continue;   // 跳过空行和注释

        }

        // 根据出现的分隔符选择切分方式

        vector<string> fields;

        if (line.find('|') != string::npos) {

            fields = split(line, '|');

        } else if (line.find(',') != string::npos) {

            fields = split(line, ',');

        } else {

            istringstream iss(line);   // 空白分隔

            string token;

            while (iss >> token) {

                fields.push_back(token);

            }

        }

        string studentId;

        string course = defaultCourse;

        string scoreText;

        if (fields.size() >= 3) {

            studentId = trim(fields[0]);

            course = trim(fields[1]);

            scoreText = trim(fields[2]);

        } else if (fields.size() == 2 && !defaultCourse.empty()) {

            studentId = trim(fields[0]);

            scoreText = trim(fields[1]);

        } else {

            result.failed++;

            result.errors.push_back("第 " + to_string(lineNo) + " 行：字段数量不足");

            continue;

        }

        double score = 0.0;

        if (!toDouble(scoreText, score)) {

            result.failed++;

            result.errors.push_back("第 " + to_string(lineNo) + " 行：成绩不是有效数字");

            continue;

        }

        try {  //批量导入，多分隔符解析，try-catch 单条失败不中断，累计成功与失败条数

            setScore(studentId, course, score);   // 复用单条录入的校验逻辑

            ++result.success;

        } catch (const AppException& ex) {

            // 单条失败不影响其他行，累计错误原因后继续解析

            result.failed++;

            result.errors.push_back("第 " + to_string(lineNo) + " 行：" + ex.what());

        }

    }

    _store.saveScores();

    return result;

}

// 报表导出

int ScoreManager::exportClassInfo(const string& className,  //报表导出，文件流写表格，复用已有统计方法，返回记录条数

                                  const string& filePath) const

{

    ofstream fout(filePath);

    if (!fout.is_open()) {

        return -1;

    }

    fout << "班级学生信息表\n";

    fout << "班级：" << className << "    导出时间：" << nowString() << "\n";

    fout << "学号\t姓名\t性别\t年级\t班级\t联系方式\n";

    int count = 0;

    for (const Student& student : _store.students()) {

        if (student.className() != className) {

            continue;

        }

        fout << student.id() << "\t" << student.name() << "\t" << student.gender()

             << "\t" << student.grade() << "\t" << student.className()

             << "\t" << student.phone() << "\n";

        ++count;

    }

    fout << "共 " << count << " 名学生\n";

    return count;

}

// 导出全科成绩单
int ScoreManager::exportScoreSheet(const string& className,

                                   const string& filePath) const

{

    ofstream fout(filePath);

    if (!fout.is_open()) {

        return -1;

    }

    fout << "班级全科成绩单\n";

    fout << "班级：" << className << "    导出时间：" << nowString() << "\n";

    fout << "学号\t姓名";

    for (const Course& course : _store.courses()) {

        fout << "\t" << course.name();

    }

    fout << "\t总分\t平均分\t绩点\n";

    int count = 0;

    for (const Student& student : _store.students()) {

        if (student.className() != className) {

            continue;

        }

        fout << student.id() << "\t" << student.name();

        for (const Course& course : _store.courses()) {

            const ScoreRecord* record = findRecord(student.id(), course.name());

            // 缺考或无记录用 "--" 占位，既直观又不会污染平均分

            fout << "\t" << (record ? toFixed(record->score(), 1) : "--");

        }

        fout << "\t" << toFixed(totalOf(student.id()), 1)

             << "\t" << toFixed(averageOf(student.id()), 2)

             << "\t" << toFixed(gpaOf(student.id()), 2) << "\n";

        ++count;

    }

    fout << "共 " << count << " 名学生\n";

    return count;

}

// 导出排名表
int ScoreManager::exportRanking(const string& className, const string& filePath,

                                const string& sortMode, const string& course,

                                bool descending) const

{

    ofstream fout(filePath);

    if (!fout.is_open()) {

        return -1;

    }

    string title = "班级排名表";

    if (sortMode == "course") {

        title += "（" + course + " 单科）";

    } else if (sortMode == "average") {

        title += "（平均分）";

    } else {

        title += "（总分）";

    }

    fout << title << "\n";

    fout << "班级：" << className << "    排序：" << (descending ? "降序" : "升序")

         << "    导出时间：" << nowString() << "\n";

    fout << "名次\t学号\t姓名\t分数\n";

    vector<RankItem> items = classRanking(className, sortMode, course, descending);

    for (const RankItem& item : items) {

        fout << item.rank << "\t" << item.id << "\t" << item.name

             << "\t" << toFixed(item.value, 2) << "\n";

    }

    fout << "共 " << items.size() << " 人\n";

    return (int)(items.size());

}

// 导出统计报表
int ScoreManager::exportStatistics(const string& className,

                                   const string& filePath) const

{

    ofstream fout(filePath);

    if (!fout.is_open()) {

        return -1;

    }

    fout << "班级学情统计报表\n";

    fout << "班级：" << className << "    导出时间：" << nowString() << "\n";

    fout << "课程\t平均分\t最高分\t最低分\t及格人数\t不及格人数\t及格率\n";

    vector<CourseStat> stats = classStats(className);

    for (const CourseStat& stat : stats) {

        fout << stat.course << "\t"

             << toFixed(stat.average, 2) << "\t"

             << toFixed(stat.highest, 1) << "\t"

             << toFixed(stat.lowest, 1) << "\t"

             << stat.passCount << "\t"

             << stat.failCount << "\t"

             << toFixed(stat.passRate, 2) << "%\n";

    }

    // 汇总：班级总分平均 / 平均分平均

    double totalSum = 0.0;

    double avgSum = 0.0;

    int studentCount = 0;

    for (const Student& student : _store.students()) {

        if (student.className() != className) {

            continue;

        }

        totalSum += totalOf(student.id());

        avgSum += averageOf(student.id());

        ++studentCount;

    }

    if (studentCount > 0) {

        fout << "班级人数：" << studentCount

             << "    总分平均：" << toFixed(totalSum / studentCount, 2)

             << "    平均分均值：" << toFixed(avgSum / studentCount, 2) << "\n";

    }

    // 分数段人数（按第一门课程展示，便于归档对比）

    if (!_store.courses().empty()) {

        string firstCourse = _store.courses().front().name();

        fout << "\n" << firstCourse << " 分数段分布：\n";

        vector<pair<string, int>> segments = scoreSegments(className, firstCourse);

        for (const pair<string, int>& pair : segments) {

            fout << pair.first << "：" << pair.second << " 人\n";

        }

    }

    return (int)(stats.size());

}

// 导出个人成绩报表
int ScoreManager::exportStudentReport(const string& studentId,

                                      const string& filePath) const

{

    const Student* target = nullptr;

    for (const Student& student : _store.students()) {

        if (student.id() == studentId) {

            target = &student;

            break;

        }

    }

    if (target == nullptr) {

        return -1;

    }

    ofstream fout(filePath);

    if (!fout.is_open()) {

        return -1;

    }

    fout << "个人成绩报表\n";

    fout << "导出时间：" << nowString() << "\n";

    fout << "学号：" << target->id() << "    姓名：" << target->name()

         << "    性别：" << target->gender() << "\n";

    fout << "年级：" << target->grade() << "    班级：" << target->className()

         << "    联系方式：" << target->phone() << "\n";

    fout << "课程\t学分\t成绩\t绩点\n";

    vector<ScoreRecord> records = recordsOf(studentId);

    for (const ScoreRecord& record : records) {

        fout << record.course() << "\t"

             << creditOf(record.course()) << "\t"

             << toFixed(record.score(), 1) << "\t"

             << toFixed(record.gradePoint(), 2) << "\n";

    }

    fout << "总分：" << toFixed(totalOf(studentId), 1)

         << "    平均分：" << toFixed(averageOf(studentId), 2)

         << "    绩点：" << toFixed(gpaOf(studentId), 2) << "\n";

    fout << "班级总分排名：" << rankInClass(studentId) << " / 共 "

         << _store.studentsOfClass(target->className()).size() << " 人\n";

    return (int)(records.size());

}

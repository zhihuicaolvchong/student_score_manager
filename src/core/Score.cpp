// ============================================================
// Score.cpp —— 成绩记录的实现
// ============================================================
#include "core/Score.h"

namespace ssm {

double ScoreRecord::gradePoint() const
{
    if (_score < 60.0) {
        return 0.0;                       // 不及格绩点为 0
    }
    // 常见 4.0 制换算：(分数 - 50) / 10，60 分 -> 1.0，90 分 -> 4.0
    double gp = (_score - 50.0) / 10.0;
    if (gp > 5.0) {
        gp = 5.0;                         // 100 分封顶 5.0，避免极端值
    }
    return gp;
}

std::ostream& operator<<(std::ostream& os, const ScoreRecord& record)
{
    os << record._studentId << " " << record._course << " " << record._score;
    return os;
}

} // namespace ssm
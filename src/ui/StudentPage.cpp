// ============================================================
// StudentPage.cpp —— 学生端界面实现
// ============================================================
#include "ui/StudentPage.h"
#include "core/DataStore.h"
#include "core/ScoreManager.h"
#include "core/AccountManager.h"
#include "core/Person.h"
#include "core/Util.h"
#include "core/Exception.h"

#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QDialog>
#include <QDateTime>
#include <QDir>

StudentPage::StudentPage(ssm::DataStore& store, ssm::ScoreManager& scoreManager,
                         ssm::AccountManager& accountManager, ssm::Student* me,
                         std::function<void()> onDataChanged, QWidget* parent)
    : QWidget(parent),
      _store(store),
      _scoreManager(scoreManager),
      _accountManager(accountManager),
      _me(me),
      _onDataChanged(onDataChanged)
{
    buildUi();
    refresh();
}

void StudentPage::buildUi()
{
    // ---- 个人信息 ----
    QGroupBox* infoBox = new QGroupBox("个人信息（只读）", this);
    _infoLabel = new QLabel(infoBox);
    _infoLabel->setTextFormat(Qt::RichText);
    QVBoxLayout* infoLayout = new QVBoxLayout(infoBox);
    infoLayout->addWidget(_infoLabel);

    // ---- 学业统计 ----
    QGroupBox* summaryBox = new QGroupBox("学业统计", this);
    _summaryLabel = new QLabel(summaryBox);
    _rankLabel = new QLabel(summaryBox);
    QVBoxLayout* summaryLayout = new QVBoxLayout(summaryBox);
    summaryLayout->addWidget(_summaryLabel);
    summaryLayout->addWidget(_rankLabel);

    // ---- 成绩明细 ----
    QGroupBox* tableBox = new QGroupBox("各科成绩明细", this);
    _table = new QTableWidget(tableBox);
    _table->setColumnCount(5);
    _table->setHorizontalHeaderLabels({"课程", "学分", "成绩", "绩点", "单科班级排名"});
    _table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    _table->setEditTriggers(QAbstractItemView::NoEditTriggers);   // 学生端全部只读
    _table->setSelectionBehavior(QAbstractItemView::SelectRows);
    QVBoxLayout* tableLayout = new QVBoxLayout(tableBox);
    tableLayout->addWidget(_table);

    // ---- 按钮 ----
    QPushButton* refreshButton = new QPushButton("刷新数据", this);
    QPushButton* exportButton = new QPushButton("导出个人成绩报表", this);
    QPushButton* loginButton = new QPushButton("查看登录记录", this);

    QHBoxLayout* buttonLayout = new QHBoxLayout;
    buttonLayout->addWidget(refreshButton);
    buttonLayout->addWidget(exportButton);
    buttonLayout->addWidget(loginButton);
    buttonLayout->addStretch();

    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(infoBox);
    mainLayout->addWidget(summaryBox);
    mainLayout->addWidget(tableBox, 1);
    mainLayout->addLayout(buttonLayout);

    connect(refreshButton, &QPushButton::clicked, this, [this]() { refresh(); });
    connect(exportButton, &QPushButton::clicked, this, [this]() { exportReport(); });
    connect(loginButton, &QPushButton::clicked, this, [this]() { showLoginHistory(); });
}

void StudentPage::refresh()
{
    if (_me == nullptr) {
        return;
    }

    // ---- 个人信息 ----
    QString info = QString("<b>%1</b>（%2）&nbsp;&nbsp;学号：%3&nbsp;&nbsp;性别：%4<br/>"
                           "年级：%5&nbsp;&nbsp;班级：%6&nbsp;&nbsp;联系方式：%7")
                       .arg(QString::fromStdString(_me->name()))
                       .arg(QString::fromStdString(_me->roleName()))
                       .arg(QString::fromStdString(_me->id()))
                       .arg(QString::fromStdString(_me->gender()))
                       .arg(_me->grade())
                       .arg(QString::fromStdString(_me->className()))
                       .arg(QString::fromStdString(_me->phone()));
    _infoLabel->setText(info);

    // ---- 统计信息 ----
    double total = _scoreManager.totalOf(_me->id());
    double average = _scoreManager.averageOf(_me->id());
    double gpa = _scoreManager.gpaOf(_me->id());
    int passed = _scoreManager.passedCourseCount(_me->id());

    _summaryLabel->setText(QString("总分：<b>%1</b>&nbsp;&nbsp;平均分：<b>%2</b>&nbsp;&nbsp;"
                                   "绩点：<b>%3</b>&nbsp;&nbsp;已通过科目：%4 门")
                               .arg(QString::fromStdString(ssm::toFixed(total, 1)))
                               .arg(QString::fromStdString(ssm::toFixed(average, 2)))
                               .arg(QString::fromStdString(ssm::toFixed(gpa, 2)))
                               .arg(passed));

    int classSize = static_cast<int>(_store.studentsOfClass(_me->className()).size());
    int totalRank = _scoreManager.rankInClass(_me->id(), "");
    _rankLabel->setText(QString("班级总分排名：<b>第 %1 名</b> / 共 %2 人")
                            .arg(totalRank)
                            .arg(classSize));

    // ---- 成绩明细 ----
    std::vector<ssm::ScoreRecord> records = _scoreManager.recordsOf(_me->id());
    _table->setRowCount(static_cast<int>(_store.courses().size()));

    int row = 0;
    for (const ssm::Course& course : _store.courses()) {
        const ssm::ScoreRecord* record = _scoreManager.findRecord(_me->id(), course.name());

        _table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(course.name())));
        _table->setItem(row, 1, new QTableWidgetItem(QString::number(course.credit(), 'f', 1)));

        if (record == nullptr) {
            // 未录入：显示“待录入”，排名列显示 "--"
            _table->setItem(row, 2, new QTableWidgetItem("待录入"));
            _table->setItem(row, 3, new QTableWidgetItem("--"));
            _table->setItem(row, 4, new QTableWidgetItem("--"));
        } else {
            _table->setItem(row, 2, new QTableWidgetItem(
                QString::fromStdString(ssm::toFixed(record->score(), 1))));
            _table->setItem(row, 3, new QTableWidgetItem(
                QString::fromStdString(ssm::toFixed(record->gradePoint(), 2))));

            int courseRank = _scoreManager.rankInClass(_me->id(), course.name());
            _table->setItem(row, 4, new QTableWidgetItem(
                courseRank > 0 ? QString("第 %1 名").arg(courseRank) : QString("--")));

            // 不及格成绩用红色标出，方便一眼看到薄弱科目
            if (!record->passed()) {
                _table->item(row, 2)->setForeground(Qt::red);
            }
        }
        ++row;
    }
    (void)records;
}

void StudentPage::exportReport()
{
    if (_me == nullptr) {
        return;
    }
    // 默认文件名带学号、姓名与日期，符合“自动规范化命名”的要求
    QString defaultName = QString("%1_%2_个人成绩报表_%3.txt")
                              .arg(QString::fromStdString(_me->id()))
                              .arg(QString::fromStdString(_me->name()))
                              .arg(QDateTime::currentDateTime().toString("yyyyMMdd"));

    QString path = QFileDialog::getSaveFileName(
        this, "导出个人成绩报表", QDir::current().filePath(defaultName),
        "文本文件 (*.txt)");
    if (path.isEmpty()) {
        return;
    }

    try {
        int count = _scoreManager.exportStudentReport(_me->id(), path.toStdString());
        if (count < 0) {
            QMessageBox::warning(this, "导出失败", "无法写入目标文件，请检查路径与权限");
            return;
        }
        _store.log().add(_me->id(), _me->roleName(), "导出报表", "个人成绩报表 -> " + path.toStdString());
        QMessageBox::information(this, "导出成功",
                                 QString("已导出 %1 条成绩记录到：\n%2").arg(count).arg(path));
        if (_onDataChanged) {
            _onDataChanged();
        }
    } catch (const std::exception& ex) {
        QMessageBox::critical(this, "导出异常", QString::fromUtf8(ex.what()));
    }
}

void StudentPage::showLoginHistory()
{
    QDialog dialog(this);
    dialog.setWindowTitle("我的登录记录");
    dialog.resize(520, 360);

    QTableWidget* table = new QTableWidget(&dialog);
    table->setColumnCount(4);
    table->setHorizontalHeaderLabels({"时间", "账号", "身份", "结果"});
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);

    std::vector<ssm::LogEntry> history = _store.log().loginHistory(_me->id());
    table->setRowCount(static_cast<int>(history.size()));
    for (std::size_t i = 0; i < history.size(); ++i) {
        const ssm::LogEntry& entry = history[i];
        table->setItem(static_cast<int>(i), 0, new QTableWidgetItem(QString::fromStdString(entry.time)));
        table->setItem(static_cast<int>(i), 1, new QTableWidgetItem(QString::fromStdString(entry.user)));
        table->setItem(static_cast<int>(i), 2, new QTableWidgetItem(QString::fromStdString(entry.role)));
        table->setItem(static_cast<int>(i), 3, new QTableWidgetItem(QString::fromStdString(entry.detail)));
    }

    QVBoxLayout* layout = new QVBoxLayout(&dialog);
    layout->addWidget(table);
    dialog.exec();
}
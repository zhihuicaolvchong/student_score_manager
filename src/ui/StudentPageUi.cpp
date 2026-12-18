// 界面搭建部分：控件创建、布局与信号槽绑定（从页面源码拆分）

#include "student/StudentPage.h"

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

#include <QDir>



void StudentPage::buildUi()



{



    // 个人信息



    QGroupBox* infoBox = new QGroupBox("个人信息（只读）", this);



    _infoLabel = new QLabel(infoBox);



    _infoLabel->setTextFormat(Qt::RichText);



    QVBoxLayout* infoLayout = new QVBoxLayout(infoBox);



    infoLayout->addWidget(_infoLabel);



    // 学业统计



    QGroupBox* summaryBox = new QGroupBox("学业统计", this);



    _summaryLabel = new QLabel(summaryBox);



    _rankLabel = new QLabel(summaryBox);



    QVBoxLayout* summaryLayout = new QVBoxLayout(summaryBox);



    summaryLayout->addWidget(_summaryLabel);



    summaryLayout->addWidget(_rankLabel);



    // 成绩明细



    QGroupBox* tableBox = new QGroupBox("各科成绩明细", this);



    _table = new QTableWidget(tableBox);



    _table->setColumnCount(5);



    _table->setHorizontalHeaderLabels({"课程", "学分", "成绩", "绩点", "单科班级排名"});



    _table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);



    _table->setEditTriggers(QAbstractItemView::NoEditTriggers);   // 学生端全部只读



    _table->setSelectionBehavior(QAbstractItemView::SelectRows);



    QVBoxLayout* tableLayout = new QVBoxLayout(tableBox);



    tableLayout->addWidget(_table);



    // 按钮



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



    connect(refreshButton, &QPushButton::clicked, this, &StudentPage::refresh);



    connect(exportButton, &QPushButton::clicked, this, &StudentPage::exportReport);



    connect(loginButton, &QPushButton::clicked, this, &StudentPage::showLoginHistory);



}






// 重新从数据层取数，刷新成绩与名次等显示
void StudentPage::refresh()  //从业务层取数刷新界面；先做空指针保护



{



    if (_me == nullptr) {



        return;



    }



    // 个人信息



    // 汇总当前学生的姓名、角色、学号、性别、年级、班级、联系方式，刷新个人信息标签；知识点：std::to_string 将整数年级转字符串，字符串用 + 拼接
    std::string info = "<b>" + _me->name() + "</b>（" + _me->roleName() + "）"
        + "&nbsp;&nbsp;学号：" + _me->id() + "&nbsp;&nbsp;性别：" + _me->gender()
        + "<br/>年级：" + std::to_string(_me->grade()) + "&nbsp;&nbsp;班级："
        + _me->className() + "&nbsp;&nbsp;联系方式：" + _me->phone();
    _infoLabel->setText(QString::fromStdString(info));



    // 统计信息



    double total = _scoreManager.totalOf(_me->id());



    double average = _scoreManager.averageOf(_me->id());



    double gpa = _scoreManager.gpaOf(_me->id());



    int passed = _scoreManager.passedCourseCount(_me->id());



    std::string summary = "总分：<b>" + toFixed(total, 1) + "</b>&nbsp;&nbsp;平均分：<b>"
        + toFixed(average, 2) + "</b>&nbsp;&nbsp;绩点：<b>" + toFixed(gpa, 2)
        + "</b>&nbsp;&nbsp;已通过科目：" + std::to_string(passed) + " 门";
    _summaryLabel->setText(QString::fromStdString(summary));



    int classSize = (int)(_store.studentsOfClass(_me->className()).size());



    int totalRank = _scoreManager.rankInClass(_me->id(), "");



    std::string rankText = "班级总分排名：<b>第 " + std::to_string(totalRank)
        + " 名</b> / 共 " + std::to_string(classSize) + " 人";
    _rankLabel->setText(QString::fromStdString(rankText));



    // 成绩明细



    _table->setRowCount((int)(_store.courses().size()));



    int row = 0;



    for (const Course& course : _store.courses()) {



        const ScoreRecord* record = _scoreManager.findRecord(_me->id(), course.name());



        _table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(course.name())));



        _table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(toFixed(course.credit(), 1))));



        if (record == nullptr) {



            // 未录入：显示“待录入”，排名列显示 "--"



            _table->setItem(row, 2, new QTableWidgetItem("待录入"));



            _table->setItem(row, 3, new QTableWidgetItem("--"));



            _table->setItem(row, 4, new QTableWidgetItem("--"));



        } else {



            _table->setItem(row, 2, new QTableWidgetItem(



                QString::fromStdString(toFixed(record->score(), 1))));



            _table->setItem(row, 3, new QTableWidgetItem(



                QString::fromStdString(toFixed(record->gradePoint(), 2))));



            int courseRank = _scoreManager.rankInClass(_me->id(), course.name());



            std::string rankText = courseRank > 0
                ? "第 " + std::to_string(courseRank) + " 名" : "--";
            _table->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(rankText)));



            // 不及格成绩用红色标出，方便一眼看到薄弱科目



            if (!record->passed()) {



                _table->item(row, 2)->setForeground(Qt::red);



            }



        }



        ++row;



    }



}




// 导出本人个人成绩报表
void StudentPage::exportReport()



{



    if (_me == nullptr) {



        return;



    }



    // 生成带学号、姓名与日期的默认导出文件名，便于规范化归档；知识点：nowString 按格式生成当前时间字符串，字符串用 + 拼接
    std::string defaultName = _me->id() + "_" + _me->name()
        + "_个人成绩报表_" + nowString("yyyyMMdd") + ".txt";
    QString path = QFileDialog::getSaveFileName(  //文件对话框选择导出路径，调业务层导出并写操作日志，异常兜底
        this, "导出个人成绩报表", QDir::current().filePath(QString::fromStdString(defaultName)),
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



        std::string msg = "已导出 " + std::to_string(count) + " 条成绩记录到：\n" + path.toStdString();
        QMessageBox::information(this, "导出成功", QString::fromStdString(msg));



    } catch (const std::exception& ex) {



        QMessageBox::critical(this, "导出异常", QString::fromStdString(ex.what()));



    }



}




// 弹窗查看本人登录记录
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



    std::vector<LogEntry> history = _store.log().loginHistory(_me->id());  // 取出当前用户的登录历史，逐行填入记录表格；知识点：std::vector 保存记录集合，循环遍历填充



    table->setRowCount((int)(history.size()));



    for (int i = 0; i < history.size(); ++i) {



        const LogEntry& entry = history[i];



        table->setItem((int)(i), 0, new QTableWidgetItem(QString::fromStdString(entry.time)));



        table->setItem((int)(i), 1, new QTableWidgetItem(QString::fromStdString(entry.user)));



        table->setItem((int)(i), 2, new QTableWidgetItem(QString::fromStdString(entry.role)));



        table->setItem((int)(i), 3, new QTableWidgetItem(QString::fromStdString(entry.detail)));



    }



    QVBoxLayout* layout = new QVBoxLayout(&dialog);



    layout->addWidget(table);



    dialog.exec();



}

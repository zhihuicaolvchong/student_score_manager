// 界面搭建部分：控件创建、布局与信号槽绑定（从页面源码拆分）

#include "teacher/TeacherPage.h"

#include "shared/Dialogs.h"

#include "core/DataStore.h"

#include "core/ScoreManager.h"

#include "core/AccountManager.h"

#include "core/Person.h"

#include "core/Util.h"

#include "core/Exception.h"

#include <QLabel>

#include <QComboBox>

#include <QLineEdit>

#include <QTableWidget>

#include <QHeaderView>

#include <QPushButton>

#include <QVBoxLayout>

#include <QHBoxLayout>

#include <QGroupBox>

#include <QTabWidget>

#include <QFileDialog>

#include <QInputDialog>

#include <QMessageBox>

#include <QDir>

#include <QColor>

#include <QStringList>

#include <string>

#include <vector>



void TeacherPage::buildUi()



{



    // 顶班级选择，只列出本教师所辖班级；未分配班级时退化为全部班级



    _classBox = new QComboBox(this);



    std::vector<std::string> classes = _me ? _me->classes() : std::vector<std::string>();



    if (classes.empty()) {



        classes = _store.classNames();



    }



    for (int i = 0; i < classes.size(); ++i) {



        _classBox->addItem(QString::fromStdString(classes[i]));



    }



    QHBoxLayout* topLayout = new QHBoxLayout;



    topLayout->addWidget(new QLabel("当前班级："));



    topLayout->addWidget(_classBox);



    topLayout->addStretch();



    QTabWidget* tabs = new QTabWidget(this);



    // 学生信息



    QWidget* studentTab = new QWidget;



    {



        _searchEdit = new QLineEdit(studentTab);



        _searchEdit->setPlaceholderText("输入学号或姓名进行模糊检索");



        QPushButton* searchButton = new QPushButton("检索", studentTab);



        QPushButton* clearButton = new QPushButton("显示全部", studentTab);



        QPushButton* editButton = new QPushButton("编辑选中学生", studentTab);



        QHBoxLayout* bar = new QHBoxLayout;



        bar->addWidget(_searchEdit, 1);



        bar->addWidget(searchButton);



        bar->addWidget(clearButton);



        bar->addWidget(editButton);



        bar->addStretch();



        _studentTable = new QTableWidget(studentTab);



        _studentTable->setColumnCount(6);



        _studentTable->setHorizontalHeaderLabels({"学号", "姓名", "性别", "年级", "班级", "联系方式"});



        _studentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);



        _studentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);



        _studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);



        QVBoxLayout* layout = new QVBoxLayout(studentTab);



        layout->addLayout(bar);



        layout->addWidget(_studentTable);



        connect(searchButton, &QPushButton::clicked, this, &TeacherPage::loadStudentTable);



        connect(clearButton, &QPushButton::clicked, this, &TeacherPage::showAllStudents);



        connect(_searchEdit, &QLineEdit::returnPressed, this, &TeacherPage::loadStudentTable);



        connect(editButton, &QPushButton::clicked, this, &TeacherPage::editSelectedStudent);



    }



    tabs->addTab(studentTab, "学生信息");



    // 成绩录入



    QWidget* scoreTab = new QWidget;



    {



        QLabel* hint = new QLabel("直接在表格中填写或修改成绩（0~100），填写完成后点击“保存成绩”。"



                                  "留空的单元格表示该科目尚未录入。", scoreTab);



        hint->setWordWrap(true);



        _scoreTable = new QTableWidget(scoreTab);



        _scoreTable->setSelectionBehavior(QAbstractItemView::SelectItems);



        QPushButton* saveButton = new QPushButton("保存成绩", scoreTab);



        QPushButton* reloadButton = new QPushButton("放弃修改并刷新", scoreTab);



        QHBoxLayout* bar = new QHBoxLayout;



        bar->addWidget(saveButton);



        bar->addWidget(reloadButton);



        bar->addStretch();



        QVBoxLayout* layout = new QVBoxLayout(scoreTab);



        layout->addWidget(hint);



        layout->addWidget(_scoreTable, 1);



        layout->addLayout(bar);



        connect(saveButton, &QPushButton::clicked, this, &TeacherPage::saveScores);



        connect(reloadButton, &QPushButton::clicked, this, &TeacherPage::loadScoreTable);



    }



    tabs->addTab(scoreTab, "成绩录入");



    // 排名管理



    QWidget* rankTab = new QWidget;



    {



        _rankModeBox = new QComboBox(rankTab);



        _rankModeBox->addItem("总分排名", "total");



        _rankModeBox->addItem("平均分排名", "average");



        _rankModeBox->addItem("单科排名", "course");



        _rankOrderBox = new QComboBox(rankTab);



        _rankOrderBox->addItem("降序（高→低）", true);



        _rankOrderBox->addItem("升序（低→高）", false);



        _rankCourseBox = new QComboBox(rankTab);



        for (int i = 0; i < _store.courses().size(); ++i) {



            _rankCourseBox->addItem(QString::fromStdString(_store.courses()[i].name()));



        }



        _rankCourseBox->setEnabled(false);



        QPushButton* refreshButton = new QPushButton("刷新排名", rankTab);



        QPushButton* exportButton = new QPushButton("导出排名表", rankTab);



        QHBoxLayout* bar = new QHBoxLayout;



        bar->addWidget(new QLabel("排序依据："));



        bar->addWidget(_rankModeBox);



        bar->addWidget(new QLabel("单科："));



        bar->addWidget(_rankCourseBox);



        bar->addWidget(new QLabel("顺序："));



        bar->addWidget(_rankOrderBox);



        bar->addWidget(refreshButton);



        bar->addWidget(exportButton);



        bar->addStretch();



        _rankTable = new QTableWidget(rankTab);



        _rankTable->setColumnCount(4);



        _rankTable->setHorizontalHeaderLabels({"名次", "学号", "姓名", "分数"});



        _rankTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);



        _rankTable->setEditTriggers(QAbstractItemView::NoEditTriggers);



        QVBoxLayout* layout = new QVBoxLayout(rankTab);



        layout->addLayout(bar);



        layout->addWidget(_rankTable);



        connect(_rankModeBox, &QComboBox::currentIndexChanged, this, &TeacherPage::onRankModeChanged);



        connect(refreshButton, &QPushButton::clicked, this, &TeacherPage::loadRanking);



        connect(_rankOrderBox, &QComboBox::currentIndexChanged, this, &TeacherPage::loadRanking);



        connect(_rankCourseBox, &QComboBox::currentIndexChanged, this, &TeacherPage::loadRanking);



        connect(exportButton, &QPushButton::clicked, this, &TeacherPage::exportRank);



    }



    tabs->addTab(rankTab, "排名管理");



    // 班级统计



    QWidget* statTab = new QWidget;



    {



        QPushButton* refreshButton = new QPushButton("刷新统计", statTab);



        QPushButton* exportButton = new QPushButton("导出统计报表", statTab);



        QHBoxLayout* topBar = new QHBoxLayout;



        topBar->addWidget(refreshButton);



        topBar->addWidget(exportButton);



        topBar->addStretch();



        _statTable = new QTableWidget(statTab);



        _statTable->setColumnCount(7);



        _statTable->setHorizontalHeaderLabels({"课程", "平均分", "最高分", "最低分",



                                               "及格人数", "不及格人数", "及格率"});



        _statTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);



        _statTable->setEditTriggers(QAbstractItemView::NoEditTriggers);



        QVBoxLayout* layout = new QVBoxLayout(statTab);



        layout->addLayout(topBar);



        layout->addWidget(_statTable, 1);



        connect(refreshButton, &QPushButton::clicked, this, &TeacherPage::loadStatistics);



        connect(exportButton, &QPushButton::clicked, this, &TeacherPage::exportStat);



    }



    tabs->addTab(statTab, "班级统计");



    // 导入导出



    QWidget* ioWidget = new QWidget;



    {



        QGroupBox* importBox = new QGroupBox("批量导入成绩（TXT / CSV）", ioWidget);



        QLabel* formatLabel = new QLabel(



            "文件每行一条记录，支持以下三种写法：\n"



            "    学号|课程|分数      学号,课程,分数      学号 课程 分数\n"



            "若只写两列（学号 分数），则统一按下方选择的课程导入。", importBox);



        formatLabel->setWordWrap(true);



        QPushButton* importButton = new QPushButton("选择文件并导入", importBox);



        QVBoxLayout* importLayout = new QVBoxLayout(importBox);



        importLayout->addWidget(formatLabel);



        importLayout->addWidget(importButton, 0, Qt::AlignLeft);



        QGroupBox* exportBox = new QGroupBox("批量导出报表", ioWidget);



        QPushButton* exportInfoButton = new QPushButton("导出学生名单", exportBox);



        QPushButton* exportScoreButton = new QPushButton("导出全科成绩单", exportBox);



        QPushButton* exportRankButton = new QPushButton("导出排名表", exportBox);



        QPushButton* exportStatButton = new QPushButton("导出统计报表", exportBox);



        QVBoxLayout* exportLayout = new QVBoxLayout(exportBox);



        exportLayout->addWidget(exportInfoButton);



        exportLayout->addWidget(exportScoreButton);



        exportLayout->addWidget(exportRankButton);



        exportLayout->addWidget(exportStatButton);



        QVBoxLayout* layout = new QVBoxLayout(ioWidget);



        layout->addWidget(importBox);



        layout->addWidget(exportBox);



        layout->addStretch();



        connect(importButton, &QPushButton::clicked, this, &TeacherPage::importScores);



        connect(exportInfoButton, &QPushButton::clicked, this, &TeacherPage::exportClassInfo);



        connect(exportScoreButton, &QPushButton::clicked, this, &TeacherPage::exportScoreSheet);



        connect(exportRankButton, &QPushButton::clicked, this, &TeacherPage::exportRank);



        connect(exportStatButton, &QPushButton::clicked, this, &TeacherPage::exportStat);



    }



    tabs->addTab(ioWidget, "导入导出");



    QVBoxLayout* mainLayout = new QVBoxLayout(this);



    mainLayout->addLayout(topLayout);



    mainLayout->addWidget(tabs, 1);



    // 切换班级后所有表格都要重新加载



    connect(_classBox, &QComboBox::currentIndexChanged, this, &TeacherPage::onClassChanged);



}


// 班级切换时刷新对应内容
void TeacherPage::onClassChanged()

{

    refresh();

}


// 排名方式切换时刷新排名表
void TeacherPage::onRankModeChanged()

{

    // 第 2 项是单科排名，此时才启用课程下拉框

    _rankCourseBox->setEnabled(_rankModeBox->currentIndex() == 2);

    loadRanking();

}


// 学生信息表部分

void TeacherPage::loadStudentTable()

{

    std::string className = currentClass();

    std::string keyword = _searchEdit ? _searchEdit->text().trimmed().toStdString() : "";

    _studentTable->setRowCount(0);

    int row = 0;

    const std::vector<Student>& students = _store.students();

    for (int i = 0; i < students.size(); ++i) {

        const Student& student = students[i];

        // 只列出当前班级的学生

        if (student.className() != className) {

            continue;

        }

        //搜索学号或姓名包含关键词也能找到

        if (!keyword.empty() &&

            student.id().find(keyword) == std::string::npos &&  // 先按班级过滤，再用子串查找匹配学号/姓名关键词；知识点：std::string::find 查找子串，npos 表示未找到

            student.name().find(keyword) == std::string::npos) {

            continue;

        }

        _studentTable->insertRow(row);

        _studentTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(student.id())));

        _studentTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(student.name())));

        _studentTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(student.gender())));

        _studentTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(std::to_string(student.grade()))));

        _studentTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(student.className())));

        _studentTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(student.phone())));

        ++row;

    }

}


// 清空检索条件，显示全部学生
void TeacherPage::showAllStudents()

{

    _searchEdit->clear();

    loadStudentTable();

}


// 编辑当前选中学生的档案
void TeacherPage::editSelectedStudent()

{

    int row = _studentTable->currentRow();

    if (row < 0) {

        QMessageBox::information(this, "提示", "请先选中一行学生记录");

        return;

    }

    std::string id = _studentTable->item(row, 0)->text().toStdString();

    Student* student = _store.findStudent(id);

    if (student == nullptr) {

        return;

    }

    // 教师只能改姓名、性别、年级、班级、联系方式，不能新增删除

    StudentDialog dialog(this, student);

    if (dialog.exec() != QDialog::Accepted) {

        return;

    }

    Student updated = dialog.value();  //选中行定位学生，弹窗取值后逐项更新档案并持久化

    student->setName(updated.name());

    student->setGender(updated.gender());

    student->setGrade(updated.grade());

    student->setClassName(updated.className());

    student->setPhone(updated.phone());

    _store.saveStudents();

    _store.log().add(_me->id(), _me->roleName(), "修改学生信息",

                     "学号 " + student->id() + " -> " + student->className());

    loadStudentTable();

}


// 成绩录入表：行=学生，列=课程

void TeacherPage::loadScoreTable()

{

    std::string className = currentClass();

    const std::vector<Course>& courses = _store.courses();

    _scoreTable->clear();

    _scoreTable->setRowCount(0);

    std::vector<std::string> headerTexts;

    headerTexts.push_back("学号");

    headerTexts.push_back("姓名");

    for (int i = 0; i < courses.size(); ++i) {

        headerTexts.push_back(courses[i].name());

    }

    headerTexts.push_back("总分");

    headerTexts.push_back("平均分");

    QStringList headers;

    for (int i = 0; i < (int)headerTexts.size(); ++i) {

        headers << QString::fromStdString(headerTexts[i]);

    }

    _scoreTable->setColumnCount(headers.size());

    _scoreTable->setHorizontalHeaderLabels(headers);

    _scoreTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    int row = 0;

    const std::vector<Student>& students = _store.students();

    for (int i = 0; i < students.size(); ++i) {

        const Student& student = students[i];

        if (student.className() != className) {

            continue;

        }

        _scoreTable->insertRow(row);

        // 学号、姓名只读，不允许在成绩表里改动

        QTableWidgetItem* idItem = new QTableWidgetItem(QString::fromStdString(student.id()));

        idItem->setFlags(idItem->flags() & ~Qt::ItemIsEditable);  // 把学号、姓名、总分、均分列设为只读；知识点：flags 按位与非运算清除可编辑标志

        _scoreTable->setItem(row, 0, idItem);

        QTableWidgetItem* nameItem = new QTableWidgetItem(QString::fromStdString(student.name()));

        nameItem->setFlags(nameItem->flags() & ~Qt::ItemIsEditable);

        _scoreTable->setItem(row, 1, nameItem);

        // 逐门课程填入已有成绩，未录入的留空

        int col = 2;

        for (int c = 0; c < courses.size(); ++c) {

            const ScoreRecord* record = _scoreManager.findRecord(student.id(), courses[c].name());

            QTableWidgetItem* item = new QTableWidgetItem(

                record != nullptr ? QString::fromStdString(toFixed(record->score(), 1)) : QString());

            item->setTextAlignment(Qt::AlignCenter);

            _scoreTable->setItem(row, col, item);

            ++col;

        }

        // 总分与平均分列只读，由程序计算

        QTableWidgetItem* totalItem = new QTableWidgetItem(

            QString::fromStdString(toFixed(_scoreManager.totalOf(student.id()), 1)));

        totalItem->setFlags(totalItem->flags() & ~Qt::ItemIsEditable);

        _scoreTable->setItem(row, col, totalItem);

        QTableWidgetItem* avgItem = new QTableWidgetItem(

            QString::fromStdString(toFixed(_scoreManager.averageOf(student.id()), 2)));

        avgItem->setFlags(avgItem->flags() & ~Qt::ItemIsEditable);

        _scoreTable->setItem(row, col + 1, avgItem);

        ++row;

    }

}


// 保存成绩：逐格校验并写入，错误集中提示

void TeacherPage::saveScores()  //逐格校验成绩，非法标红并收集错误；单条失败不中断，最后汇总提示

{

    const std::vector<Course>& courses = _store.courses();

    int savedCount = 0;

    std::vector<std::string> errors;

    // 逐行逐格读取表格内容，校验通过后写入成绩库

    for (int row = 0; row < _scoreTable->rowCount(); ++row) {

        QTableWidgetItem* idItem = _scoreTable->item(row, 0);

        if (idItem == nullptr) {

            continue;

        }

        std::string studentId = idItem->text().toStdString();

        for (int c = 0; c < courses.size(); ++c) {

            QTableWidgetItem* item = _scoreTable->item(row, 2 + (int)(c));

            if (item == nullptr) {

                continue;

            }

            std::string text = trim(item->text().toStdString());

            if (text.empty()) {

                continue;   // 留空表示尚未录入，不覆盖已有成绩

            }

            double score = 0.0;

            if (!toDouble(text, score)) {

                // 内容不是数字：标红该单元格并记入错误清单

                item->setBackground(QColor(255, 220, 220));

                errors.push_back("第 " + std::to_string(row + 1) + " 行 " +
                                 courses[c].name() + "：成绩“" + text + "”不是数字");

                continue;

            }

            try {

                _scoreManager.setScore(studentId, courses[c].name(), score);

                item->setBackground(Qt::white);

                ++savedCount;

            } catch (const AppException& ex) {

                // 单条非法成绩只标红该单元格，不影响其他成绩保存

                item->setBackground(QColor(255, 220, 220));

                errors.push_back("第 " + std::to_string(row + 1) + " 行 " +
                                 courses[c].name() + "：" + ex.what());

            }

        }

    }

    // 成绩入库后重新刷新成绩表、排名表和统计表

    _store.saveScores();

    loadScoreTable();

    loadRanking();

    loadStatistics();

    if (errors.empty()) {

        std::string msg = "已保存 " + std::to_string(savedCount) + " 条成绩记录";
        QMessageBox::information(this, "保存成功", QString::fromStdString(msg));

    } else {

        std::string joinedErrors;

        for (int i = 0; i < (int)errors.size(); ++i) {

            if (i > 0) {

                joinedErrors += "\n";

            }

            joinedErrors += errors[i];

        }

        std::string msg = "成功 " + std::to_string(savedCount) + " 条，失败 "
            + std::to_string(errors.size()) + " 条：\n\n" + joinedErrors;
        QMessageBox::warning(this, "部分成绩未能保存", QString::fromStdString(msg));

    }

}


// 排名表

void TeacherPage::loadRanking()

{

    std::string className = currentClass();

    std::string mode = _rankModeBox->currentData().toString().toStdString();

    bool descending = _rankOrderBox->currentData().toBool();

    // 单科排名时才取所选课程，总分/平均分排名不传课程名

    std::string course;

    if (mode == "course") {

        course = _rankCourseBox->currentText().toStdString();

    }

    std::vector<RankItem> items = _scoreManager.classRanking(className, mode, course, descending);

    // 填入名次、学号、姓名与分数

    _rankTable->setRowCount((int)(items.size()));

    for (int i = 0; i < items.size(); ++i) {

        int row = (int)(i);

        _rankTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(std::to_string(items[i].rank))));

        _rankTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(items[i].id)));

        _rankTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(items[i].name)));

        _rankTable->setItem(row, 3, new QTableWidgetItem(

            QString::fromStdString(toFixed(items[i].value, 2))));

    }

}


// 班级统计表

void TeacherPage::loadStatistics()

{

    std::vector<CourseStat> stats = _scoreManager.classStats(currentClass());

    _statTable->setRowCount((int)(stats.size()));

    // 逐门课程填入平均分、最高/最低分、及格与不及格人数、及格率

    for (int i = 0; i < stats.size(); ++i) {

        int row = (int)(i);

        const CourseStat& stat = stats[i];

        _statTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(stat.course)));

        _statTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(toFixed(stat.average, 2))));

        _statTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(toFixed(stat.highest, 1))));

        _statTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(toFixed(stat.lowest, 1))));

        _statTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(std::to_string(stat.passCount))));

        _statTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(std::to_string(stat.failCount))));

        _statTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(toFixed(stat.passRate, 2)) + "%"));

    }

}


// 批量导入成绩

void TeacherPage::importScores()

{

    QString path = QFileDialog::getOpenFileName(this, "选择成绩文件", QDir::currentPath(),

                                                "文本文件 (*.txt *.csv);;所有文件 (*.*)");

    if (path.isEmpty()) {

        return;

    }

    // 询问默认课程：文件中若为两列（学号 分数），则归入该课程

    std::vector<std::string> courseNames;

    for (int i = 0; i < _store.courses().size(); ++i) {

        courseNames.push_back(_store.courses()[i].name());

    }

    QStringList qCourseNames;

    for (int i = 0; i < (int)courseNames.size(); ++i) {

        qCourseNames << QString::fromStdString(courseNames[i]);

    }

    bool ok = false;

    QString defaultCourse = QInputDialog::getItem(this, "选择默认课程",

                                                  "两列格式的成绩将归入此课程：",

                                                  qCourseNames, 0, false, &ok);

    if (!ok) {

        return;

    }

    try {

        ImportResult result = _scoreManager.importFromFile(  //文件选择与默认课程确认后批量导入，完成后刷新各表，错误截断展示

            path.toStdString(), defaultCourse.toStdString());

        _store.log().add(_me->id(), _me->roleName(), "批量导入成绩",

                         "文件 " + path.toStdString() + "，成功 " +

                         std::to_string(result.success) + " 条，失败 " +

                         std::to_string(result.failed) + " 条");

        std::string message = "导入完成：成功 " + std::to_string(result.success)
            + " 条，失败 " + std::to_string(result.failed) + " 条";

        if (!result.errors.empty()) {

            std::vector<std::string> list;

            // 最多列出前 10 条错误，避免弹窗过长

            for (int i = 0; i < (int)result.errors.size() && i < 10; ++i) {

                list.push_back(result.errors[i]);

            }

            if ((int)result.errors.size() > 10) {

                list.push_back("…… 其余 " + std::to_string(result.errors.size() - 10) + " 条错误已省略");

            }

            std::string joinedList;

            for (int i = 0; i < (int)list.size(); ++i) {

                if (i > 0) {

                    joinedList += "\n";

                }

                joinedList += list[i];

            }

            message += "\n\n" + joinedList;

        }

        QMessageBox::information(this, "批量导入", QString::fromStdString(message));

        // 导入完成后刷新各表格，展示最新成绩

        refresh();

    } catch (const std::exception& ex) {

        QMessageBox::critical(this, "导入失败", QString::fromStdString(ex.what()));

    }

}


// 各类报表导出

void TeacherPage::exportClassInfo()

{

    exportByType("学生名单");

}


// 导出全科成绩单
void TeacherPage::exportScoreSheet()

{

    exportByType("全科成绩单");

}


// 导出排名表
void TeacherPage::exportRank()

{

    exportByType("排名表");

}


// 导出统计报表
void TeacherPage::exportStat()

{

    exportByType("统计报表");

}


// 按类型选择对应的导出方法
void TeacherPage::exportByType(const std::string& type)  //分支按报表类型调用对应导出方法，成功后记操作日志

{

    std::string className = currentClass();

    if (className.empty()) {

        QMessageBox::information(this, "提示", "请先选择班级");

        return;

    }

    // 生成带班级、报表类型与日期的默认导出文件名；知识点：nowString 按格式生成当前时间字符串，字符串用 + 拼接
    std::string defaultName = className + "_" + type + "_" + nowString("yyyyMMdd") + ".txt";
    QString path = QFileDialog::getSaveFileName(this, "导出 " + QString::fromStdString(type),
                                                QDir::current().filePath(QString::fromStdString(defaultName)),
                                                "文本文件 (*.txt)");

    if (path.isEmpty()) {

        return;

    }

    int count = -1;

    // 按报表类型调用对应的导出方法

    if (type == "学生名单") {

        count = _scoreManager.exportClassInfo(className, path.toStdString());

    } else if (type == "全科成绩单") {

        count = _scoreManager.exportScoreSheet(className, path.toStdString());

    } else if (type == "排名表") {

        std::string mode = _rankModeBox->currentData().toString().toStdString();

        bool descending = _rankOrderBox->currentData().toBool();

        std::string course = (mode == "course") ? _rankCourseBox->currentText().toStdString() : "";

        count = _scoreManager.exportRanking(className, path.toStdString(), mode, course, descending);

    } else if (type == "统计报表") {

        count = _scoreManager.exportStatistics(className, path.toStdString());

    }

    if (count < 0) {

        QMessageBox::warning(this, "导出失败", "无法写入目标文件，请检查路径是否可写");

        return;

    }

    // 写出成功后把本次导出记入操作日志

    _store.log().add(_me->id(), _me->roleName(), "导出报表",

                     className + " " + type + " -> " + path.toStdString());

    std::string msg = "已导出 " + type + " 到：\n" + path.toStdString()
        + "\n（记录数：" + std::to_string(count) + "）";
    QMessageBox::information(this, "导出成功", QString::fromStdString(msg));

}

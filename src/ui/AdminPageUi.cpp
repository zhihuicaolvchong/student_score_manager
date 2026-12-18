// 界面搭建部分：控件创建、布局与信号槽绑定（从页面源码拆分）

#include "admin/AdminPage.h"

#include "admin/AdminDialogs.h"

#include "shared/Dialogs.h"

#include "core/DataStore.h"

#include "core/ScoreManager.h"

#include "core/AccountManager.h"

#include "core/Person.h"

#include "core/Util.h"

#include "core/Exception.h"

#include <QLabel>

#include <QLineEdit>

#include <QTableWidget>

#include <QHeaderView>

#include <QPushButton>

#include <QVBoxLayout>

#include <QHBoxLayout>

#include <QGroupBox>

#include <QTabWidget>

#include <QFileDialog>

#include <QMessageBox>

#include <QDir>

#include <string>

#include <vector>



void AdminPage::buildUi()



{



    QTabWidget* tabs = new QTabWidget(this);



    // 账号管理



    QWidget* accountTab = new QWidget;



    {



        _accountTable = new QTableWidget(accountTab);



        _accountTable->setColumnCount(5);



        _accountTable->setHorizontalHeaderLabels({"账号", "姓名", "角色", "状态", "备注"});



        _accountTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);



        _accountTable->setEditTriggers(QAbstractItemView::NoEditTriggers);



        _accountTable->setSelectionBehavior(QAbstractItemView::SelectRows);



        QPushButton* addButton = new QPushButton("新增账号", accountTab);



        QPushButton* removeButton = new QPushButton("删除账号", accountTab);



        QPushButton* toggleButton = new QPushButton("启用 / 禁用", accountTab);



        QPushButton* resetButton = new QPushButton("重置密码", accountTab);



        QPushButton* refreshButton = new QPushButton("刷新", accountTab);



        QHBoxLayout* bar = new QHBoxLayout;



        bar->addWidget(addButton);



        bar->addWidget(removeButton);



        bar->addWidget(toggleButton);



        bar->addWidget(resetButton);



        bar->addWidget(refreshButton);



        bar->addStretch();



        QVBoxLayout* layout = new QVBoxLayout(accountTab);



        layout->addLayout(bar);



        layout->addWidget(_accountTable);



        connect(addButton, &QPushButton::clicked, this, &AdminPage::addAccount);



        connect(removeButton, &QPushButton::clicked, this, &AdminPage::removeAccount);



        connect(toggleButton, &QPushButton::clicked, this, &AdminPage::toggleAccount);



        connect(resetButton, &QPushButton::clicked, this, &AdminPage::resetPassword);



        connect(refreshButton, &QPushButton::clicked, this, &AdminPage::loadAccounts);



    }



    tabs->addTab(accountTab, "账号管理");



    // 学生档案



    QWidget* studentTab = new QWidget;



    {



        _studentTable = new QTableWidget(studentTab);



        _studentTable->setColumnCount(7);



        _studentTable->setHorizontalHeaderLabels({"学号", "姓名", "性别", "年级", "班级",



                                                  "联系方式", "已录成绩数"});



        _studentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);



        _studentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);



        _studentTable->setSelectionBehavior(QAbstractItemView::SelectRows);



        QPushButton* addButton = new QPushButton("新增学生", studentTab);



        QPushButton* editButton = new QPushButton("编辑学生", studentTab);



        QPushButton* removeButton = new QPushButton("删除学生", studentTab);



        QPushButton* refreshButton = new QPushButton("刷新", studentTab);



        QHBoxLayout* bar = new QHBoxLayout;



        bar->addWidget(addButton);



        bar->addWidget(editButton);



        bar->addWidget(removeButton);



        bar->addWidget(refreshButton);



        bar->addStretch();



        QVBoxLayout* layout = new QVBoxLayout(studentTab);



        layout->addLayout(bar);



        layout->addWidget(_studentTable);



        connect(addButton, &QPushButton::clicked, this, &AdminPage::addStudent);



        connect(editButton, &QPushButton::clicked, this, &AdminPage::editStudent);



        connect(removeButton, &QPushButton::clicked, this, &AdminPage::removeStudent);



        connect(refreshButton, &QPushButton::clicked, this, &AdminPage::loadStudents);



    }



    tabs->addTab(studentTab, "学生档案");



    // 操作日志



    QWidget* logTab = new QWidget;



    {



        _logSearchEdit = new QLineEdit(logTab);



        _logSearchEdit->setPlaceholderText("按账号、身份、操作类型或内容检索");



        QPushButton* searchButton = new QPushButton("检索", logTab);



        QPushButton* allButton = new QPushButton("显示全部", logTab);



        QPushButton* exportButton = new QPushButton("导出日志", logTab);



        QPushButton* clearButton = new QPushButton("清空日志（仅管理员）", logTab);



        QHBoxLayout* bar = new QHBoxLayout;



        bar->addWidget(_logSearchEdit, 1);



        bar->addWidget(searchButton);



        bar->addWidget(allButton);



        bar->addWidget(exportButton);



        bar->addWidget(clearButton);



        _logTable = new QTableWidget(logTab);



        _logTable->setColumnCount(5);



        _logTable->setHorizontalHeaderLabels({"时间", "账号", "身份", "操作", "内容"});



        _logTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);



        _logTable->setEditTriggers(QAbstractItemView::NoEditTriggers);



        QVBoxLayout* layout = new QVBoxLayout(logTab);



        layout->addLayout(bar);



        layout->addWidget(_logTable);



        connect(searchButton, &QPushButton::clicked, this, &AdminPage::loadLogs);



        connect(allButton, &QPushButton::clicked, this, &AdminPage::showAllLogs);



        connect(_logSearchEdit, &QLineEdit::returnPressed, this, &AdminPage::loadLogs);



        connect(exportButton, &QPushButton::clicked, this, &AdminPage::exportLogs);



        connect(clearButton, &QPushButton::clicked, this, &AdminPage::clearLogs);



    }



    tabs->addTab(logTab, "操作日志");



    // 数据维护



    QWidget* dataTab = new QWidget;



    {



        _dataInfoLabel = new QLabel(dataTab);



        _dataInfoLabel->setTextFormat(Qt::RichText);



        _dataInfoLabel->setWordWrap(true);



        QGroupBox* backupBox = new QGroupBox("备份与恢复", dataTab);



        QPushButton* backupButton = new QPushButton("备份当前数据", backupBox);



        QPushButton* restoreButton = new QPushButton("从备份恢复", backupBox);



        QPushButton* reloadButton = new QPushButton("重新载入数据", backupBox);



        QLabel* tip = new QLabel("备份会把数据目录下的全部 txt 文件复制到你选择的文件夹；"



                                 "恢复会用备份文件覆盖当前数据并重新载入。", backupBox);



        tip->setWordWrap(true);



        QVBoxLayout* backupLayout = new QVBoxLayout(backupBox);



        backupLayout->addWidget(tip);



        backupLayout->addWidget(backupButton);



        backupLayout->addWidget(restoreButton);



        backupLayout->addWidget(reloadButton);



        backupLayout->addStretch();



        QVBoxLayout* layout = new QVBoxLayout(dataTab);



        layout->addWidget(_dataInfoLabel);



        layout->addWidget(backupBox);



        layout->addStretch();



        connect(backupButton, &QPushButton::clicked, this, &AdminPage::backupData);



        connect(restoreButton, &QPushButton::clicked, this, &AdminPage::restoreData);



        connect(reloadButton, &QPushButton::clicked, this, &AdminPage::reloadData);



    }



    tabs->addTab(dataTab, "数据维护");



    QVBoxLayout* mainLayout = new QVBoxLayout(this);



    mainLayout->addWidget(tabs);



}




// 账号列表



void AdminPage::loadAccounts()

{
    const std::vector<Account>& accounts = _accountManager.accounts();

    _accountTable->setRowCount((int)(accounts.size()));

    for (int i = 0; i < accounts.size(); ++i) {
        const Account& account = accounts[i];
        int row = (int)(i);
        std::string name = "-";

        Person* person = _store.findPerson(account.id, account.role);  //账号表用 findPerson 关联档案姓名，角色转中文，禁用账号标红

        if (person != nullptr) {
            name = person->name();
        }

        std::string roleText = account.role;
        if (account.role == "student") {
            roleText = "学生";
        } else if (account.role == "teacher") {
            roleText = "教师";
        } else if (account.role == "admin") {
            roleText = "超级管理员";
        }

        _accountTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(account.id)));
        _accountTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(name)));
        _accountTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(roleText)));
        _accountTable->setItem(row, 3, new QTableWidgetItem(account.enabled ? "启用" : "禁用"));

        QTableWidgetItem* noteItem = new QTableWidgetItem(
            account.enabled ? "" : "该账号当前无法登录");

        if (!account.enabled) {
            noteItem->setForeground(Qt::red);
        }

        _accountTable->setItem(row, 4, noteItem);
    }
}




// 学生档案列表



void AdminPage::loadStudents()



{



    const std::vector<Student>& students = _store.students();



    _studentTable->setRowCount((int)(students.size()));



    for (int i = 0; i < students.size(); ++i) {



        const Student& student = students[i];



        int row = (int)(i);



        _studentTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(student.id())));



        _studentTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(student.name())));



        _studentTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(student.gender())));



        _studentTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(std::to_string(student.grade()))));



        _studentTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(student.className())));



        _studentTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(student.phone())));



        int recordCount = (int)(_scoreManager.recordsOf(student.id()).size());  //学生档案表附带每人成绩记录条数



        _studentTable->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(std::to_string(recordCount))));



    }



}




// 日志列表（支持检索）



void AdminPage::loadLogs()



{



    std::string keyword = trim(_logSearchEdit->text().toStdString());



    std::vector<LogEntry> entries = _store.log().search(keyword);  // 按关键词检索日志，逐行填入日志表格；知识点：std::vector 保存检索结果，循环遍历填充



    _logTable->setRowCount((int)(entries.size()));



    for (int i = 0; i < entries.size(); ++i) {



        const LogEntry& entry = entries[i];



        int row = (int)(i);



        _logTable->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(entry.time)));



        _logTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(entry.user)));



        _logTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(entry.role)));



        _logTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(entry.action)));



        _logTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(entry.detail)));



    }



}




// 清空关键词，显示全部日志
void AdminPage::showAllLogs()



{



    _logSearchEdit->clear();



    loadLogs();



}




// 账号操作



void AdminPage::addAccount()



{



    AccountDialog dialog(this);



    if (dialog.exec() != QDialog::Accepted) {



        return;



    }



    std::string id = dialog.id().toStdString();



    try {



        if (_accountManager.exists(id)) {



            throw DataException("账号 " + id + " 已存在");



        }



        std::string role = dialog.role().toStdString();



        if (role == "student") {  //按角色分支创建学生/教师档案，再建登录账号；查重防止重复



            if (_store.findStudent(id) != nullptr) {



                throw DataException("学号 " + id + " 已存在于学生档案中");



            }



            Student student(id, dialog.name().toStdString(),



                                  dialog.gender().toStdString(), dialog.grade(),



                                  dialog.className().toStdString(),



                                  dialog.phone().toStdString());



            _store.students().push_back(student);



            _store.saveStudents();



        } else {



            if (_store.findTeacher(id) != nullptr) {



                throw DataException("工号 " + id + " 已存在于教师档案中");



            }



            Teacher teacher(id, dialog.name().toStdString(),



                                 dialog.gender().toStdString(),



                                 dialog.phone().toStdString());



            // 把教师填写的班级按逗号拆分，支持一个教师管理多个班；知识点：split 按分隔符拆分字符串，结果存入 vector



            std::vector<std::string> parts = split(dialog.className().toStdString(), ',');



            for (int i = 0; i < parts.size(); ++i) {



                std::string cls = trim(parts[i]);



                if (!cls.empty()) {



                    teacher.addClass(cls);



                }



            }



            _store.teachers().push_back(teacher);



            _store.saveAll();



        }



        _accountManager.addAccount(id, dialog.password().toStdString(), role);



        _store.log().add(_me->id(), _me->roleName(), "新增账号",



                         "账号 " + id + "，角色 " + role);



        refresh();



        std::string msg = "账号 " + dialog.id().toStdString() + " 创建成功，初始密码 "
            + dialog.password().toStdString();
        QMessageBox::information(this, "新增成功", QString::fromStdString(msg));



    } catch (const std::exception& ex) {



        QMessageBox::warning(this, "新增失败", QString::fromStdString(ex.what()));



    }



}




// 删除当前选中账号
void AdminPage::removeAccount()



{



    int row = _accountTable->currentRow();



    if (row < 0) {



        QMessageBox::information(this, "提示", "请先选中要删除的账号");



        return;



    }



    std::string id = _accountTable->item(row, 0)->text().toStdString();



    if (_me != nullptr && id == _me->id()) {  //禁止删除当前登录的管理员账号，确认后再删除



        QMessageBox::warning(this, "禁止操作", "不能删除当前登录的管理员账号");



        return;



    }



    std::string question = "确定删除账号 " + id + " 吗？删除后该账号无法登录。";
    if (QMessageBox::question(this, "确认删除", QString::fromStdString(question))



        != QMessageBox::Yes) {



        return;



    }



    try {



        _accountManager.removeAccount(id);



        refresh();



    } catch (const std::exception& ex) {



        QMessageBox::warning(this, "删除失败", QString::fromStdString(ex.what()));



    }



}




// 启用或禁用当前账号
void AdminPage::toggleAccount()



{



    int row = _accountTable->currentRow();



    if (row < 0) {



        QMessageBox::information(this, "提示", "请先选中一个账号");



        return;



    }



    std::string id = _accountTable->item(row, 0)->text().toStdString();



    bool enabled = _accountManager.isEnabled(id);



    try {



        _accountManager.setEnabled(id, !enabled);



        refresh();



    } catch (const std::exception& ex) {



        QMessageBox::warning(this, "操作失败", QString::fromStdString(ex.what()));



    }



}




// 重置当前账号密码
void AdminPage::resetPassword()



{



    int row = _accountTable->currentRow();



    if (row < 0) {



        QMessageBox::information(this, "提示", "请先选中一个账号");



        return;



    }



    std::string id = _accountTable->item(row, 0)->text().toStdString();



    std::string question = "将账号 " + id + " 的密码重置为 123456 吗？";
    if (QMessageBox::question(this, "重置密码", QString::fromStdString(question))



        != QMessageBox::Yes) {



        return;



    }



    try {



        _accountManager.resetPassword(id, "123456");



        QMessageBox::information(this, "完成", "密码已重置为 123456");



        refresh();



    } catch (const std::exception& ex) {



        QMessageBox::warning(this, "操作失败", QString::fromStdString(ex.what()));



    }



}




// 学生档案操作（管理员拥有全量增删改权限）



void AdminPage::addStudent()



{



    StudentDialog dialog(this, nullptr);



    if (dialog.exec() != QDialog::Accepted) {



        return;



    }



    Student student = dialog.value();



    if (_store.findStudent(student.id()) != nullptr) {



        QMessageBox::warning(this, "新增失败", "该学号已存在");



        return;



    }



    _store.students().push_back(student);



    _store.saveStudents();



    // 同步创建登录账号，初始密码 123456



    if (!_accountManager.exists(student.id())) {



        _accountManager.addAccount(student.id(), "123456", "student");



    }



    _store.log().add(_me->id(), _me->roleName(), "新增学生",



                     student.id() + " " + student.name());



    refresh();



}




// 编辑当前选中学生档案
void AdminPage::editStudent()



{



    int row = _studentTable->currentRow();



    if (row < 0) {



        QMessageBox::information(this, "提示", "请先选中一名学生");



        return;



    }



    std::string id = _studentTable->item(row, 0)->text().toStdString();



    Student* student = _store.findStudent(id);



    if (student == nullptr) {



        return;



    }



    StudentDialog dialog(this, student);



    if (dialog.exec() != QDialog::Accepted) {



        return;



    }



    Student updated = dialog.value();



    student->setName(updated.name());



    student->setGender(updated.gender());



    student->setGrade(updated.grade());



    student->setClassName(updated.className());



    student->setPhone(updated.phone());



    _store.saveStudents();



    _store.log().add(_me->id(), _me->roleName(), "修改学生信息", id);



    refresh();



}




// 删除当前学生及其全部成绩
void AdminPage::removeStudent()



{



    int row = _studentTable->currentRow();



    if (row < 0) {



        QMessageBox::information(this, "提示", "请先选中一名学生");



        return;



    }



    std::string id = _studentTable->item(row, 0)->text().toStdString();



    std::string question = "删除学生 " + id + " 会同时删除其账号与全部成绩，确定继续吗？";
    if (QMessageBox::question(this, "确认删除", QString::fromStdString(question))



        != QMessageBox::Yes) {



        return;



    }



    // 1) 级联删除成绩记录与学生档案



    _store.removeStudentCascade(id);  //级联删除，先清成绩与档案，再删除对应登录账号



    // 2) 删除登录账号



    if (_accountManager.exists(id)) {



        _accountManager.removeAccount(id);



    }



    _store.log().add(_me->id(), _me->roleName(), "删除学生", id + " 及其成绩、账号");



    refresh();



}




// 日志导出与清空



void AdminPage::exportLogs()  //日志导出；清空动作本身也留一条记录，便于审计

{
    // 生成带时间戳的默认导出文件名，避免多次导出互相覆盖；知识点：nowString 按格式生成当前时间字符串
    std::string defaultName = "操作日志_" + nowString("yyyyMMdd_hhmmss") + ".txt";

    QString path = QFileDialog::getSaveFileName(this, "导出日志",
                                                QDir::current().filePath(QString::fromStdString(defaultName)),
                                                "文本文件 (*.txt)");

    if (path.isEmpty()) {
        return;
    }

    int count = _store.log().exportTo(path.toStdString());

    if (count < 0) {
        QMessageBox::warning(this, "导出失败", "无法写入目标文件");
        return;
    }

    // 拼接导出条数与保存路径，在成功弹窗中提示；知识点：std::to_string 将整数转字符串，字符串用 + 拼接
    std::string msg = "已导出 " + std::to_string(count) + " 条日志到：\n" + path.toStdString();
    QMessageBox::information(this, "导出成功", QString::fromStdString(msg));
}




// 清空全部日志
void AdminPage::clearLogs()



{



    if (QMessageBox::question(this, "确认清空",



                              "清空后历史日志无法恢复，确定继续吗？")



        != QMessageBox::Yes) {



        return;



    }



    _store.log().clearAll();



    // 清空动作本身也留一条记录，便于审计



    _store.log().add(_me->id(), _me->roleName(), "清空日志", "管理员清空了历史操作日志");



    loadLogs();



    refresh();



}




// 备份与恢复



void AdminPage::backupData()  //备份，目录选择，时间戳命名防止互相覆盖

{
    std::string dir = QFileDialog::getExistingDirectory(this, "选择备份目录", QDir::currentPath()).toStdString();

    if (dir.empty()) {
        return;
    }

    // 生成带时间戳的备份目录名，避免多次备份互相覆盖；知识点：nowString 按格式生成当前时间字符串
    std::string target = dir + "/backup_" + nowString("yyyyMMdd_hhmmss");

    if (_store.backupTo(target)) {
        _store.log().add(_me->id(), _me->roleName(), "数据备份", target);
        QMessageBox::information(this, "备份成功", QString::fromStdString("数据已备份到：\n" + target));
        refresh();
    } else {
        QMessageBox::warning(this, "备份失败", "无法创建备份目录，请检查路径权限");
    }
}




// 从备份目录恢复数据
void AdminPage::restoreData()  //恢复，用备份覆盖当前数据，成功后重载账号与内存数据



{



    QString dir = QFileDialog::getExistingDirectory(this, "选择备份目录", QDir::currentPath());



    if (dir.isEmpty()) {



        return;



    }



    if (QMessageBox::question(this, "确认恢复",



                              "恢复会用备份文件覆盖当前数据，确定继续吗？")



        != QMessageBox::Yes) {



        return;



    }



    try {



        if (_store.restoreFrom(dir.toStdString())) {



            _accountManager.load();



            _store.log().add(_me->id(), _me->roleName(), "数据恢复", dir.toStdString());



            refresh();



            QMessageBox::information(this, "恢复成功", "数据已从备份恢复并重新载入");



        } else {



            QMessageBox::warning(this, "恢复失败", "备份目录不存在或文件不完整");



        }



    } catch (const std::exception& ex) {



        QMessageBox::critical(this, "恢复异常", QString::fromStdString(ex.what()));



    }



}




// 重新从文件加载数据
void AdminPage::reloadData()  //重新从文件载入全部数据并刷新界面



{



    try {



        _store.loadAll();



        _accountManager.load();



        refresh();



        QMessageBox::information(this, "完成", "数据已重新载入");



    } catch (const std::exception& ex) {



        QMessageBox::critical(this, "载入失败", QString::fromStdString(ex.what()));



    }



}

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



// 构造管理员页面
AdminPage::AdminPage(DataStore& store, ScoreManager& scoreManager,



                     AccountManager& accountManager, Admin* me,



                     QWidget* parent)



    : QWidget(parent),



      _store(store),



      _scoreManager(scoreManager),



      _accountManager(accountManager),



      _me(me)



{



    buildUi();



    refresh();



}






// 重新从数据层取数，刷新成绩与名次等显示
void AdminPage::refresh()



{



    loadAccounts();



    loadStudents();



    loadLogs();



    if (_dataInfoLabel != nullptr) {



        // 汇总数据目录与学生、教师、课程、成绩、日志条数，刷新顶部统计标签；知识点：std::to_string 将整数转字符串，字符串用 + 拼接
        std::string info = "数据目录：<b>" + _store.dir() + "</b><br/>学生 "
            + std::to_string(_store.students().size()) + " 人 &nbsp; 教师 "
            + std::to_string(_store.teachers().size()) + " 人 &nbsp; 课程 "
            + std::to_string(_store.courses().size()) + " 门 &nbsp; 成绩记录 "
            + std::to_string(_store.scores().size()) + " 条 &nbsp; 日志 "
            + std::to_string(_store.log().entries().size()) + " 条";
        _dataInfoLabel->setText(QString::fromStdString(info));



    }



}

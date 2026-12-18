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



// 构造学生页面并绑定各管理器
StudentPage::StudentPage(DataStore& store, ScoreManager& scoreManager,



                         AccountManager& accountManager, Student* me,



                         QWidget* parent)



    : QWidget(parent),  //页面构造，绑定仓储/管理器与当前用户，建界面后刷新数据



      _store(store),



      _scoreManager(scoreManager),



      _accountManager(accountManager),



      _me(me)



{



    buildUi();



    refresh();



}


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

#include <string>

#include <vector>

TeacherPage::TeacherPage(DataStore& store, ScoreManager& scoreManager,

                         AccountManager& accountManager, Teacher* me,

                         QWidget* parent)

    : QWidget(parent),

      _store(store),

      _scoreManager(scoreManager),

      _accountManager(accountManager),

      _me(me)

{

    // 教师端不涉及账号管理，仅保留引用以备后续扩展

    (void)_accountManager;  //(void) 抑制未使用引用警告，教师端不做账号管理

    buildUi();

    refresh();

}


// 返回当前选中的班级名
std::string TeacherPage::currentClass() const

{

    return _classBox->currentText().toStdString();

}

// 重新从数据层取数，刷新成绩与名次等显示
void TeacherPage::refresh()

{

    loadStudentTable();

    loadScoreTable();

    loadRanking();

    loadStatistics();

}

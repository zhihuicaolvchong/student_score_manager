// main.cpp —— 系统统一入口：登录后按角色分派对应主窗口

#include <QApplication>
#include <QDir>
#include <QMessageBox>
#include <string>

#include "shared/AppPaths.h"
#include "shared/LoginDialog.h"
#include "shared/MainWindows.h"
#include "core/DataStore.h"
#include "core/AccountManager.h"
#include "core/ScoreManager.h"
#include "core/Person.h"
#include "core/Exception.h"

// 程序入口：初始化数据、完成登录并按角色分派主窗口
int main(int argc, char* argv[])

{

    QApplication app(argc, argv);

    QApplication::setApplicationName("学生成绩管理系统");

    std::string dataDir = resolveDataDir(argc, argv);

    // 首次运行时数据目录可能不存在，先创建出来，再由 DataStore 生成示例数据

    QDir(QString::fromStdString(dataDir)).mkpath(".");

    try {

        DataStore store(dataDir);

        store.loadAll();

        AccountManager accountManager(store);

        accountManager.load();

        ScoreManager scoreManager(store);

        bool keepRunning = true;

        while (keepRunning) {

            LoginDialog loginDialog(&accountManager);

            loginDialog.setWindowTitle("学生成绩管理系统 - 登录");

            if (loginDialog.exec() != QDialog::Accepted) {

                break;

            }

            Person* user = loginDialog.user();

            std::string role = user->roleName();

            if (role == "学生") {

                Student* student = store.findStudent(user->id());

                if (student == nullptr) {

                    QMessageBox::information(nullptr, "提示", "未找到对应的学生档案");

                    continue;

                }

                StudentWindow window(store, scoreManager, accountManager, student);

                window.show();

                app.exec();

                keepRunning = window.logoutRequested();

            } else if (role == "超级管理员") {

                Admin* admin = store.findAdmin(user->id());

                if (admin == nullptr) {

                    QMessageBox::information(nullptr, "提示", "未找到对应的管理员档案");

                    continue;

                }

                AdminWindow window(store, scoreManager, accountManager, admin);

                window.show();

                app.exec();

                keepRunning = window.logoutRequested();

            } else if (role == "教师") {

                Teacher* teacher = store.findTeacher(user->id());

                if (teacher == nullptr) {

                    QMessageBox::information(nullptr, "提示", "未找到对应的教师档案");

                    continue;

                }

                TeacherWindow window(store, scoreManager, accountManager, teacher);

                window.show();

                app.exec();

                keepRunning = window.logoutRequested();

            } else {

                QMessageBox::information(nullptr, "提示", "无法识别当前账号角色，请联系管理员核对");

                continue;

            }

        }

    } catch (const AppException& ex) {

        QMessageBox::critical(nullptr, "启动失败", QString::fromUtf8(ex.what()));

        return 1;

    } catch (const std::exception& ex) {

        QMessageBox::critical(nullptr, "系统异常", QString::fromUtf8(ex.what()));

        return 1;

    }

    return 0;

}

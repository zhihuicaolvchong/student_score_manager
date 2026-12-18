// Exception.h —— 自定义异常类体系

// 设计思路：所有异常都继承 runtime_error，界面上只需 catch 基类即可统一提示

// 说明：本头文件只放类声明，构造函数实现见 Exception.cpp

#ifndef EXCEPTION_H

#define EXCEPTION_H

#include <stdexcept>

#include <string>

using namespace std;

// 应用异常基类：公有继承标准库 runtime_error，复用其 what() 返回错误信息

class AppException : public runtime_error

{

public:

    // 构造业务异常基类，保存错误信息
    AppException(const string& message);

};

// 成绩非法：成绩不在 0~100 区间，或不是数字

class ScoreException : public AppException

{

public:

    // 成绩相关异常
    ScoreException(const string& message);

};

// 登录失败：账号不存在、密码错误、账号被禁用

class LoginException : public AppException

{

public:

    // 登录相关异常
    LoginException(const string& message);

};

// 数据文件异常：文件打不开、格式错误、记录不存在

class DataException : public AppException

{

public:

    // 数据读写相关异常
    DataException(const string& message);

};

// 权限异常：越权操作（例如学生尝试修改成绩）

class PermissionException : public AppException

{

public:

    // 权限越界异常
    PermissionException(const string& message);

};

#endif // EXCEPTION_H

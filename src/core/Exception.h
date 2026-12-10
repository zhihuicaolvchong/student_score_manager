// ============================================================
// Exception.h —— 自定义异常类体系
// 对应教材：第9章 异常处理（throw / try / catch / 自定义异常类 / std::exception）
// 设计思路：所有异常都继承 std::runtime_error，界面上只需 catch 基类即可统一提示
// ============================================================
#ifndef EXCEPTION_H
#define EXCEPTION_H

#include <stdexcept>
#include <string>

namespace ssm {

// 应用异常基类：继承标准库 exception，重写 what()
class AppException : public std::runtime_error
{
public:
    explicit AppException(const std::string& message)
        : std::runtime_error(message) {}
};

// 成绩非法：成绩不在 0~100 区间，或不是数字
class ScoreException : public AppException
{
public:
    ScoreException(const std::string& message) : AppException(message) {}
};

// 登录失败：账号不存在、密码错误、账号被禁用
class LoginException : public AppException
{
public:
    LoginException(const std::string& message) : AppException(message) {}
};

// 数据文件异常：文件打不开、格式错误、记录不存在
class DataException : public AppException
{
public:
    DataException(const std::string& message) : AppException(message) {}
};

// 权限异常：越权操作（例如学生尝试修改成绩）
class PermissionException : public AppException
{
public:
    PermissionException(const std::string& message) : AppException(message) {}
};

} // namespace ssm

#endif // EXCEPTION_H
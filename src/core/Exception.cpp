//自定义异常类的构造函数
#include "core/Exception.h"

using namespace std;

// 构造业务异常基类，保存错误信息
AppException::AppException(const string& message)

    : runtime_error(message)  //自定义异常类，公有继承标准异常，初始化列表保存错误信息

{

}

// 成绩相关异常
ScoreException::ScoreException(const string& message)  //派生异常类，继承基类异常，按业务（成绩/登录/数据/权限）分类

    : AppException(message)

{

}

// 登录相关异常
LoginException::LoginException(const string& message)

    : AppException(message)

{

}

// 数据读写相关异常
DataException::DataException(const string& message)

    : AppException(message)

{

}

// 权限越界异常
PermissionException::PermissionException(const string& message)

    : AppException(message)

{

}

// 通用工具函数

#include "core/Util.h"

using namespace std;

// 按分隔符切分字符串
vector<string> split(const string& text, char delim)

{

    vector<string> parts;

    istringstream iss(text);      // 字符串流：把字符串当成输入流来解析  //字符串流，把字符串当作输入流，配合 getline 按分隔符切分

    string item;

    while (getline(iss, item, delim)) {

        parts.push_back(item);  //vector 动态扩容，保存切分出的各段字符串

    }

    // 处理末尾缺少分隔符时 getline 取不到最后一段的情况

    if (!text.empty() && text.back() == delim) {

        parts.push_back("");

    }

    return parts;

}

// 去掉字符串首尾空白字符
string trim(const string& text)

{

    const char* ws = " \t\r\n";

    string::size_type begin = text.find_first_not_of(ws);  //string 查找算法，定位首尾非空白位置，再用 substr 截取

    if (begin == string::npos) {

        return "";

    }

    string::size_type end = text.find_last_not_of(ws);

    return text.substr(begin, end - begin + 1);

}

// 按指定格式生成当前时间字符串
string nowString(const char* format)

{

    time_t t = time(nullptr);  //标准库时间函数，time/localtime/strftime 生成格式化时间字符串

    tm local{};

#if defined(_WIN32)

    localtime_s(&local, &t);

#else

    localtime_r(&local, &t);

#endif

    char buf[64] = {0};

    strftime(buf, sizeof(buf), format, &local);

    return string(buf);

}

// 尝试把字符串转为 double，成功返回 true
bool toDouble(const string& text, double& value)

{

    istringstream iss(trim(text));

    double temp = 0.0;

    iss >> temp;  //字符串流类型转换，依据流状态判断能否转为有效数字

    if (iss.fail()) {                  // 流的内部状态：转换失败时置 failbit

        return false;

    }

    iss >> ws;

    if (!iss.eof()) {                  // 还有残留字符，说明不是纯数字

        return false;

    }

    value = temp;

    return true;

}

// 保留指定小数位并转为字符串
string toFixed(double value, int prec)

{

    ostringstream oss;

    oss << fixed << setprecision(prec);  //输出流操纵符 fixed/setprecision 控制小数位数

    oss << value;

    return oss.str();

}

// 判断字符串是否全部由数字组成
bool isAllDigits(const string& text)

{

    if (text.empty()) {

        return false;

    }

    for (char ch : text) {  //范围 for 遍历字符，逐个判断是否全部为数字

        if (ch < '0' || ch > '9') {

            return false;

        }

    }

    return true;

}

// 按列宽对齐一行文本
string padRow(const vector<string>& values,

                   const vector<int>& widths)

{

    ostringstream oss;

    for (int i = 0; i < values.size(); ++i) {

        int width = (i < widths.size()) ? widths[i] : 12;

        // 中文字符占两个字节宽度

        oss << left << setw(width) << values[i];  //输出对齐，setw/left 按列宽排版一行文本

    }

    return oss.str();

}

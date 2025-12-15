
#include "StringUtils.h"

namespace StringUtils {

    std::string Slice(const std::string &str, ssize_t start, ssize_t end) noexcept {
        ssize_t len = str.length();
        start = (start < 0) ? (len + start) : start;
        end = (end <= 0) ? (len + end) : end;
    
        if (start < 0) start = 0;
        if (end > len) end = len;
    
        if (start >= end || start >= len || end <= 0) {
            return "";
        }
        return str.substr(start, end - start);
    }

std::string Capitalize(const std::string &str) noexcept {
    if (str.empty()) return "";
    std::string result = str;
    if (result[0] >= 'a' && result[0] <= 'z') {
        result[0] -= 32; // 转换为大写
    }
    for (size_t i = 1; i < result.length(); ++i) {
        if (result[i] >= 'A' && result[i] <= 'Z') {
            result[i] += 32; // 转换为小写
        }
    }
    return result;
}

std::string Upper(const std::string &str) noexcept {
    std::string result;
    result.reserve(str.size()); // Preallocate memory to improve performance

    for (char ch : str) {
        result.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
    }

    return result;
}

std::string Lower(const std::string &str) noexcept {
    std::string result;
    result.reserve(str.size()); // Preallocate memory to improve performance

    for (char ch : str) {
        result.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
    }

    return result;
}

std::string LStrip(const std::string &str) noexcept {
    auto it = str.begin();
    //loop detect if their are spaces in the string, or just move to the next and next char
    while (it != str.end() && std::isspace(static_cast<unsigned char>(*it))) {
        ++it; //move forward
    }
    return std::string(it, str.end());
}

std::string RStrip(const std::string &str) noexcept {
    auto it = str.end();
    while (it != str.begin() && std::isspace(static_cast<unsigned char>(*(it - 1)))) {
        --it; //move to the left
    }
    return std::string(str.begin(), it);
}

std::string Strip(const std::string &str) noexcept {
    return RStrip(LStrip(str));
}

std::string Center(const std::string &str, int width, char fill) noexcept{
    int length = str.length();
    if(width <= length){
       return str;
    }
    int x = width - length;
    int leftx = x/2;
    int rightx = x - x/2;
   return std::string(leftx, fill) + str + std::string(rightx, fill);
   }
   
   std::string RJust(const std::string &str, int width, char fill) noexcept{
    int length = str.length();
    if(width <= length){
       return str;
    }
    int x = width - length;
   return std::string(x, fill) + str;
   }
   
   std::string LJust(const std::string &str, int width, char fill) noexcept{//i change the order because I just figure out my return is wrong and I am lazy to fix the return hahaha
    int length = str.length();
    if(width <= length){
       return str;
    }
    int x = width - length;
   return str+std::string(x, fill);
       return "";
   }

   std::string Replace(const std::string &str, const std::string &old_value, const std::string &rep) noexcept {
    std::string result;
    for (size_t i = 0; i < str.size(); i++) {
        bool match = true;
        if (i + old_value.size() <= str.size()) {//in size
            for (size_t j = 0; j < old_value.size(); j++) {//ckech
                if (str[i + j] != old_value[j]) {
                    match = false;
                    break;
                }
            }
        } else {
            match = false;
        }
        if (match) {//replace
            for (size_t k = 0; k < rep.size(); k++) {
                result.push_back(rep[k]);
            }
            i += old_value.size() - 1;
        } else {
            result.push_back(str[i]);//push back
        }
    }
    return result;
}

std::vector<std::string> Split(const std::string &str, const std::string &splt) noexcept {
    std::vector<std::string> result;

    // **如果分隔符为空**，按 Python 方式分割：基于空白字符，去除多余空格
    if (splt.empty()) {
        std::string temp;
        for (char ch : str) {
            if (!std::isspace(ch)) {
                temp += ch;  // 收集非空白字符
            } else if (!temp.empty()) {
                result.push_back(temp);
                temp.clear();
            }
        }
        if (!temp.empty()) {
            result.push_back(temp);
        }
        return result;
    }

    // **如果输入字符串为空，返回空数组**
    if (str.empty()) {
        return result;
    }

    size_t start = 0;
    size_t end;

    // **遍历字符串，查找分隔符，进行切割**
    while ((end = str.find(splt, start)) != std::string::npos) {
        result.push_back(str.substr(start, end - start)); // 提取子字符串
        start = end + splt.size();
    }

    // **添加最后一个子串**
    if (start < str.size()) {
        result.push_back(str.substr(start));
    }

    return result;
}

std::string Join(const std::string &str, const std::vector<std::string> &vect) noexcept {
    if (vect.empty()) return ""; // 处理空向量情况

    std::string result;
    bool first = true; // 标记是否为第一个元素

    for (const auto & word : vect) {
        if (first) {
            result += word; // 第一个元素不加分隔符
            first = false;
        } 
        else {
            result += str + word; // 其他元素前面加分隔符
        }
    }

    return result;
}

std::string ExpandTabs(const std::string &str, int tabsize) noexcept {
        std::string result;
        int column = 0;
        for (size_t i = 0; i < str.size(); i++) {
            char c = str[i];
            if (c == '\t') {
                if (tabsize <= 0) {
                } else {
                    int offset = tabsize - (column % tabsize);//amount
                    if (offset == 0) {
                        offset = tabsize;
                    }
                    for (int k = 0; k < offset; k++) {
                        result.push_back(' ');
                    }
                    column += offset;
                }
            } else {
                result.push_back(c);
                if (c == '\n' || c == '\r') {
                    column = 0;
                } else {
                    column++;
                }
            }
        }
        return result;
    }
    
    
int EditDistance(const std::string &left, const std::string &right, bool ignorecase) noexcept{
        std::string s1, s2;
        if (ignorecase) {//lower letter first
            for (size_t i = 0; i < left.size(); i++) {
                s1.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(left[i]))));
            }
            for (size_t i = 0; i < right.size(); i++) {
                s2.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(right[i]))));
            }
        } else {
            s1 = left;
            s2 = right;
        }
        std::vector< std::vector<int> > dp(s1.size() + 1, std::vector<int>(s2.size() + 1, 0));
        for (size_t i = 0; i <= s1.size(); i++) {
            dp[i][0] = static_cast<int>(i);
        }
        for (size_t j = 0; j <= s2.size(); j++) {
            dp[0][j] = static_cast<int>(j);
        }
        for (size_t i = 1; i <= s1.size(); i++) {
            for (size_t j = 1; j <= s2.size(); j++) {
                int cost = (s1[i - 1] == s2[j - 1]) ? 0 : 1;
                int del = dp[i - 1][j] + 1;
                int ins = dp[i][j - 1] + 1;
                int rep = dp[i - 1][j - 1] + cost;
                int m = del;
                if (ins < m) {
                    m = ins;
                }
                if (rep < m) {
                    m = rep;
                }
                dp[i][j] = m;//record s1,s2 which is delete insert replace
            }
        }
        return dp[s1.size()][s2.size()];
    }
    }
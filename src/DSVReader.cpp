
#include "DSVReader.h"
#include <vector>
#include <stdexcept>
#include <iostream>

// PIMPL 结构体
struct CDSVReader::SImplementation {
    std::shared_ptr<CDataSource> DDataSource;
    char DDelimiter;

    // 在构造函数里，如果 delimiter 是双引号，则替换为逗号
    SImplementation(std::shared_ptr<CDataSource> src, char delimiter)
        : DDataSource(std::move(src))
    {
        if (delimiter == '"') {
            delimiter = ',';
        }
        DDelimiter = delimiter;
    }
};

CDSVReader::CDSVReader(std::shared_ptr<CDataSource> src, char delimiter)
    : DImplementation(std::make_unique<SImplementation>(std::move(src), delimiter)) {}

CDSVReader::~CDSVReader() = default;

bool CDSVReader::End() const {
    return DImplementation->DDataSource->End();
}

bool CDSVReader::ReadRow(std::vector<std::string> &row) {
    row.clear();
    std::string field;
    auto &datasrc = DImplementation->DDataSource;
    char delim = DImplementation->DDelimiter;

    bool fieldHasQuote = false; // 是否处于"引号字段"解析模式
    bool fieldStarted = false;  // 是否已经开始解析某个字段

    while (true) {
        char c;
        if (!datasrc->Get(c)) {//end
            if (!field.empty() || fieldStarted) {//not end
                row.push_back(field);//add last one
                return true;
            }
            return false;
        }
        if (!fieldStarted) {
            fieldStarted = true;
            if (c == '"') {
                // 进入引号字段模式
                fieldHasQuote = true;
                continue;
            } 
            else if (c == delim) {
                // 空字段
                row.push_back(field); // field 为空串
                field.clear();
                fieldStarted = false; // 准备下一个字段
                continue;
            }
            else if (c == '\n' || c == '\r') {
                // 空字段 + 本行结束
                // 回车\r 还要看看后面是不是 \n，一并跳过
                if (c == '\r') {
                    char peekCh;
                    if (datasrc->Peek(peekCh) && peekCh == '\n') {
                        datasrc->Get(peekCh); // 消费 \n
                    }
                }
                row.push_back(field); // 空字段
                return true;
            }
            // 否则就是普通字段的第一个字符
            field.push_back(c);
            continue;
        }
        if (fieldHasQuote) {
            if (c == '"') {
                // 看看下一个字符是不是也是引号 -> 代表转义
                char peekCh;
                if (datasrc->Peek(peekCh)) {
                    if (peekCh == '"') {
                        // 这是转义的引号，读取下一个并加到字段中
                        datasrc->Get(peekCh);
                        field.push_back('"');
                    } else {
                        // 说明遇到结束引号
                        fieldHasQuote = false;
                    }
                } else {
                    // 到末尾了，直接把它视为结束引号
                    fieldHasQuote = false;
                }
            } 
            else {
                // 普通字符，加入字段
                field.push_back(c);
            }
        }
        else {
            if (c == delim) {
                row.push_back(field);
                field.clear();
                fieldStarted = false; //next
            }
            else if (c == '\n' || c == '\r') {//end
                if (c == '\r') {
                    // \r\n 组合处理
                    char peekCh;
                    if (datasrc->Peek(peekCh) && peekCh == '\n') {
                        datasrc->Get(peekCh); //take \n
                    }
                }
                row.push_back(field);
                return true;
            }
            else {
                if (c == '"') {//check for double """"
                    char peekCh;
                    if (datasrc->Peek(peekCh) && peekCh == '"') {
                        datasrc->Get(peekCh); // if "" then"
                        field.push_back('"');
                    } else {
                        field.push_back('"');
                    }
                } else {
                    field.push_back(c);
                }
            }
        }
    }
}
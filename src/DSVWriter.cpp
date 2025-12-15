
#include "DSVWriter.h"
#include <iostream>

struct CDSVWriter::SImplementation {
    std::shared_ptr<CDataSink> DDataSink;
    char DDelimiter;
    bool DQuoteAll;
    std::string DNewline;  // 可自定义换行符

    SImplementation(std::shared_ptr<CDataSink> sink, char delimiter, bool quoteall, std::string newline = "\n")
        : DDataSink(std::move(sink)), DDelimiter(delimiter), DQuoteAll(quoteall), DNewline(std::move(newline)) {}
};

CDSVWriter::CDSVWriter(std::shared_ptr<CDataSink> sink, char delimiter, bool quoteall)
    : DImplementation(std::make_unique<SImplementation>(std::move(sink), delimiter, quoteall)) {}

CDSVWriter::~CDSVWriter() = default;

bool CDSVWriter::WriteRow(const std::vector<std::string>& r) {
    auto& sink = DImplementation->DDataSink;
    char delimiter = DImplementation->DDelimiter;
    bool quoteall = DImplementation->DQuoteAll;
    std::string newline = DImplementation->DNewline;
    std::string line;

    for (const auto& field : r) {
        bool needQuote = quoteall ||
                         (field.find(delimiter) != std::string::npos) ||
                         (field.find('"') != std::string::npos) ||
                         (field.find('\n') != std::string::npos) ||
                         (field.find('\r') != std::string::npos) ||
                         (field.find('\t') != std::string::npos);
        if (needQuote) {
            line.push_back('"');
        }
        for (char ch : field) {
            if (ch == '"') {
                line.append("\"\""); // 转义引号
            } else {
                line.push_back(ch);
            }
        }
        if (needQuote) {
            line.push_back('"');
        }
        line.push_back(delimiter);
    }

    if (!line.empty()) {
        line.resize(line.size() - 1);  // 去除最后一个分隔符
        line.append(newline);
    } else {
        line.append(newline);  // 处理空行情况
    }

    try {
        return sink->Write(std::vector<char>(line.begin(), line.end()));
    } catch (const std::exception &e) {
        std::cerr << "DSVWriter Error: " << e.what() << std::endl;
        return false;
    }
}
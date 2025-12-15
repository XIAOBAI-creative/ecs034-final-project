
#include "XMLWriter.h"
#include <vector>
#include <memory>
#include <string>
static std::string EscapeXML(const std::string &input) {
    std::string result;
    result.reserve(input.size()); // less repeat
    for(char c : input) {
        switch(c){
            case '&':  result += "&amp;";  break;
            case '<':  result += "&lt;";   break;
            case '>':  result += "&gt;";   break;
            case '"':  result += "&quot;"; break;
            case '\'': result += "&apos;"; break;
            default:   result.push_back(c);break;
        }
    }
    return result;
}
struct CXMLWriter::SImplementation {
    std::shared_ptr<CDataSink> DDataSink;
    std::vector<std::string>   DTagStack; // for un close tag
    SImplementation(std::shared_ptr<CDataSink> sink)
        : DDataSink(std::move(sink)) {}
};

CXMLWriter::CXMLWriter(std::shared_ptr<CDataSink> s)
    : DImplementation(std::make_unique<SImplementation>(std::move(s))) {}//constrcutor, deconstructor

CXMLWriter::~CXMLWriter() = default;

bool CXMLWriter::WriteEntity(const SXMLEntity &e) {
    std::string x;
    switch (e.DType) {
        case SXMLEntity::EType::StartElement: {
            DImplementation->DTagStack.push_back(e.DNameData);//after push stack
            x = "<" + e.DNameData;
            for (const auto &attr : e.DAttributes) {
                std::string escapedValue = EscapeXML(attr.second);
                x += " " + attr.first + "=\"" + escapedValue + "\"";
            }
            x += ">";
            break;
        }
        case SXMLEntity::EType::EndElement: {//same then pop
            if (!DImplementation->DTagStack.empty() &&
                DImplementation->DTagStack.back() == e.DNameData) {
                DImplementation->DTagStack.pop_back();
            }
            x = "</" + e.DNameData + ">";
            break;
        }
        case SXMLEntity::EType::CompleteElement: {
            x = "<" + e.DNameData;
            for (const auto &attr : e.DAttributes) {
                std::string escapedValue = EscapeXML(attr.second);
                x += " " + attr.first + "=\"" + escapedValue + "\"";
            }
            x += "/>";
            break;
        }
        case SXMLEntity::EType::CharData: {//speical
            x = EscapeXML(e.DNameData);
            break;
        }
    }
    return DImplementation->DDataSink->Write(std::vector<char>(x.begin(), x.end()));
}

bool CXMLWriter::Flush() {//remain tag
    while (!DImplementation->DTagStack.empty()) {
        SXMLEntity e;
        e.DType = SXMLEntity::EType::EndElement;
        e.DNameData = DImplementation->DTagStack.back();
        DImplementation->DTagStack.pop_back();//pop
        
        if (!WriteEntity(e)) {
            return false;
        }
    }
    return true;
}
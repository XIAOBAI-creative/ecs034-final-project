
#include "XMLReader.h"
#include <expat.h>
#include <iostream>
#include <cstring>
#include <vector>
#include <deque>

struct CXMLReader::SImplementation {//just similar steps
    std::shared_ptr<CDataSource> DDataSource;
    XML_Parser DParser;
    std::deque<SXMLEntity> DParsedEntities;
    std::string AccumulatedText;
    SImplementation(std::shared_ptr<CDataSource> src)
        : DDataSource(std::move(src)), DParser(XML_ParserCreate(nullptr)) {
        XML_SetUserData(DParser, this);
        XML_SetElementHandler(DParser, start, end);
        XML_SetCharacterDataHandler(DParser, text);
    }
    ~SImplementation() {
        XML_ParserFree(DParser);
    }

    static void FlushTextIfNeeded(SImplementation *impl){//if not empty then push out
        if(!impl->AccumulatedText.empty()){
            SXMLEntity e;
            e.DType = SXMLEntity::EType::CharData;
            e.DNameData = impl->AccumulatedText;
            impl->DParsedEntities.push_back(e);
            impl->AccumulatedText.clear();
        }
    }

    static void start(void* userData, const XML_Char* name, const XML_Char** attrs) {
        auto impl = static_cast<SImplementation*>(userData);
        FlushTextIfNeeded(impl);//the text we have push out as chardata

        SXMLEntity e;
        e.DType = SXMLEntity::EType::StartElement;
        e.DNameData = name;
        for (int i = 0; attrs[i]; i += 2) {
            e.DAttributes.push_back({attrs[i], attrs[i + 1]});
        }
        impl->DParsedEntities.push_back(e);
    }

    static void end(void* userData, const XML_Char* name) {
        auto impl = static_cast<SImplementation*>(userData);
        FlushTextIfNeeded(impl);//flush before end
        SXMLEntity e;
        e.DType = SXMLEntity::EType::EndElement;
        e.DNameData = name;
        impl->DParsedEntities.push_back(e);
    }

    static void text(void* userData, const XML_Char* s, int len) {
        auto impl = static_cast<SImplementation*>(userData);
        impl->AccumulatedText.append(s, len);//cumlate in AccumulatedText
    }
};
CXMLReader::CXMLReader(std::shared_ptr<CDataSource> s)
    : DImplementation(std::make_unique<SImplementation>(std::move(s))) {}

CXMLReader::~CXMLReader() = default;

bool CXMLReader::ReadEntity(SXMLEntity& e, bool skipcdata) {
    std::vector<char> buffer;
    const size_t bufSize = 8192;

    while (true) {
        if (!DImplementation->DParsedEntities.empty()) {
            e = DImplementation->DParsedEntities.front();
            DImplementation->DParsedEntities.pop_front();
            if (skipcdata && e.DType == SXMLEntity::EType::CharData) {
                continue;  
            }
            return true;
        }
        if (DImplementation->DDataSource->End()) {//end
            return false;
        }
        buffer.clear();//read
        if (!DImplementation->DDataSource->Read(buffer, bufSize)) {
            return false;
        }
        size_t length = buffer.size();
        int isFinal = DImplementation->DDataSource->End() ? 1 : 0;
        if (XML_Parse(DImplementation->DParser, buffer.data(), static_cast<int>(length), isFinal) == XML_STATUS_ERROR) {
            std::cerr << "XML Parsing error: " 
                      << XML_ErrorString(XML_GetErrorCode(DImplementation->DParser))
                      << std::endl;
            return false;
        }
    }
}

//can we make the varible name be shorter in next project, it is hard to type (ಥ_ಥ)
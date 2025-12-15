#include <gtest/gtest.h>
#include "StringDataSink.h"
#include "StringDataSource.h"
#include "XMLWriter.h"
#include "XMLReader.h"

// **测试 XML 解析（基础）**
TEST(XMLReaderTest, ParseBasicXML) {
    std::string xml = "<User><Name>William</Name></User>";
    auto dataSource = std::make_shared<CStringDataSource>(xml);
    CXMLReader xmlReader(dataSource);

    SXMLEntity entity;

    // 解析 <User> 标签
    EXPECT_TRUE(xmlReader.ReadEntity(entity));
    EXPECT_EQ(entity.DType, SXMLEntity::EType::StartElement);
    EXPECT_EQ(entity.DNameData, "User");

    // 解析 <Name> 标签
    EXPECT_TRUE(xmlReader.ReadEntity(entity));
    EXPECT_EQ(entity.DType, SXMLEntity::EType::StartElement);
    EXPECT_EQ(entity.DNameData, "Name");

    // 解析 Name 内容 "William"
    EXPECT_TRUE(xmlReader.ReadEntity(entity));
    EXPECT_EQ(entity.DType, SXMLEntity::EType::CharData);
    EXPECT_EQ(entity.DNameData, "William");

    // 解析 </Name> 结束标签
    EXPECT_TRUE(xmlReader.ReadEntity(entity));
    EXPECT_EQ(entity.DType, SXMLEntity::EType::EndElement);
    EXPECT_EQ(entity.DNameData, "Name");

    // 解析 </User> 结束标签
    EXPECT_TRUE(xmlReader.ReadEntity(entity));
    EXPECT_EQ(entity.DType, SXMLEntity::EType::EndElement);
    EXPECT_EQ(entity.DNameData, "User");

    // 确保读取完毕
    EXPECT_FALSE(xmlReader.ReadEntity(entity));
}

// **测试 XML 写入（基础）**
TEST(XMLWriterTest, WriteBasicXML) {
    auto dataSink = std::make_shared<CStringDataSink>();
    CXMLWriter xmlWriter(dataSink);

    // 构造 XML
    xmlWriter.WriteEntity({SXMLEntity::EType::StartElement, "User", {}});
    xmlWriter.WriteEntity({SXMLEntity::EType::StartElement, "Name", {}});
    xmlWriter.WriteEntity({SXMLEntity::EType::CharData, "William"});
    xmlWriter.WriteEntity({SXMLEntity::EType::EndElement, "Name"});
    xmlWriter.WriteEntity({SXMLEntity::EType::EndElement, "User"});
    xmlWriter.Flush();

    EXPECT_EQ(dataSink->String(), "<User><Name>William</Name></User>");
}
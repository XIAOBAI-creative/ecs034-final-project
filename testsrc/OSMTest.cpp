
#include <gtest/gtest.h>
#include "OpenStreetMap.h"
#include "XMLReader.h"
#include "StringDataSource.h"
#include "StreetMap.h"
#include <memory>
#include <string>

// 嵌入 davis.osm 中的一部分数据
static const std::string davisOSMTestData = R"(
<osm version="0.6" generator="osmconvert 0.8.5">
    <node id="1897585090" lat="38.5451" lon="-121.7407"/>
    <node id="267529638" lat="38.5452" lon="-121.7408"/>
    <node id="1897585122" lat="38.5453" lon="-121.7409"/>
    <node id="268832860" lat="38.5454" lon="-121.7410"/>
    <node id="366771459" lat="38.5460" lon="-121.7420"/>
    <node id="1790276514" lat="38.5461" lon="-121.7421"/>
    <way id="540647732">
        <nd ref="1897585090"/>
        <nd ref="267529638"/>
        <nd ref="1897585122"/>
        <nd ref="268832860"/>
        <tag k="highway" v="secondary"/>
        <tag k="name" v="5th Street"/>
        <tag k="oneway" v="no"/>
    </way>
    <way id="540649875">
        <nd ref="366771459"/>
        <nd ref="1790276514"/>
        <tag k="cycleway" v="lane"/>
        <tag k="highway" v="tertiary"/>
        <tag k="name" v="F Street"/>
        <tag k="oneway" v="no"/>
        <tag k="maxspeed" v="25 mph"/>
    </way>
</osm>)";

// TEST 1: 检查基础解析是否正确
TEST(OpenStreetMap_RealData, BasicLoadTest) {
    auto source = std::make_shared<CStringDataSource>(davisOSMTestData);
    auto reader = std::make_shared<CXMLReader>(source);
    COpenStreetMap osm(reader);

    EXPECT_EQ(osm.NodeCount(), 6);  // 6 个节点
    EXPECT_EQ(osm.WayCount(), 2);   // 2 条路径
}

// TEST 2: 检查路径属性解析是否正确
TEST(OpenStreetMap_RealData, WayAttributeTest) {
    auto source = std::make_shared<CStringDataSource>(davisOSMTestData);
    auto reader = std::make_shared<CXMLReader>(source);
    COpenStreetMap osm(reader);

    auto way1 = osm.WayByID(540647732);
    ASSERT_NE(way1, nullptr);
    EXPECT_EQ(way1->GetAttribute("highway"), "secondary");
    EXPECT_EQ(way1->GetAttribute("name"), "5th Street");
    EXPECT_EQ(way1->GetAttribute("oneway"), "no");

    auto way2 = osm.WayByID(540649875);
    ASSERT_NE(way2, nullptr);
    EXPECT_EQ(way2->GetAttribute("highway"), "tertiary");
    EXPECT_EQ(way2->GetAttribute("name"), "F Street");
    EXPECT_EQ(way2->GetAttribute("oneway"), "no");
}

// TEST 3: 验证路径中的节点是否存在
TEST(OpenStreetMap_RealData, WayNodeConsistencyTest) {
    auto source = std::make_shared<CStringDataSource>(davisOSMTestData);
    auto reader = std::make_shared<CXMLReader>(source);
    COpenStreetMap osm(reader);

    auto way = osm.WayByID(540647732);
    ASSERT_NE(way, nullptr);

    for (std::size_t i = 0; i < way->NodeCount(); ++i) {
        auto node = osm.NodeByID(way->GetNodeID(i));
        EXPECT_NE(node, nullptr) << "Way 540647732 引用了不存在的节点 " << way->GetNodeID(i);
    }
}

// TEST 4: 查询不存在的路径
TEST(OpenStreetMap_RealData, NonExistentWayTest) {
    auto source = std::make_shared<CStringDataSource>(davisOSMTestData);
    auto reader = std::make_shared<CXMLReader>(source);
    COpenStreetMap osm(reader);

    auto way = osm.WayByID(999999999ULL); // 这个 ID 不存在
    EXPECT_EQ(way, nullptr);
}
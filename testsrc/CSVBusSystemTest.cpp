
#include <gtest/gtest.h>
#include "DSVReader.h"
#include "StringDataSource.h"
#include "CSVBusSystem.h"

// 测试空的 CSV 文件
TEST(CSVBusSystem, HandlesEmptyCSV) {
    auto InStreamStops = std::make_shared<CStringDataSource>("");
    auto InStreamRoutes = std::make_shared<CStringDataSource>("");
    auto CSVReaderStops = std::make_shared<CDSVReader>(InStreamStops, ',');
    auto CSVReaderRoutes = std::make_shared<CDSVReader>(InStreamRoutes, ',');

    CCSVBusSystem busSystem(CSVReaderStops, CSVReaderRoutes);

    EXPECT_EQ(busSystem.StopCount(), 0);
    EXPECT_EQ(busSystem.RouteCount(), 0);
}

// 测试只有表头的 CSV 文件
TEST(CSVBusSystem, HandlesCSVWithOnlyHeaders) {
    auto InStreamStops = std::make_shared<CStringDataSource>("stop_id,node_id");
    auto InStreamRoutes = std::make_shared<CStringDataSource>("route,stop_id");
    auto CSVReaderStops = std::make_shared<CDSVReader>(InStreamStops, ',');
    auto CSVReaderRoutes = std::make_shared<CDSVReader>(InStreamRoutes, ',');

    CCSVBusSystem busSystem(CSVReaderStops, CSVReaderRoutes);

    EXPECT_EQ(busSystem.StopCount(), 0);
    EXPECT_EQ(busSystem.RouteCount(), 0);
}

// 测试 StopByIndex 函数
TEST(CSVBusSystem, StopByIndex) {
    // 使用一组测试数据
    auto routesrc = std::make_shared<CStringDataSource>(
        "route,stop_id\n"
        "A,22258\n"
        "A,22169\n"
        "A,22000\n"
        "A,22005\n"
        "A,22007\n"
        "A,22011\n"
        "A,22031\n"
        "A,22033"
    );
    auto stopsrc = std::make_shared<CStringDataSource>(
        "stop_id,node_id\n"
        "22043,2849810514\n"
        "22358,2849805223\n"
        "22105,3954294407\n"
        "22175,5598639595\n"
        "22174,3119663186\n"
        "22177,2599137935\n"
        "22176,2607436578\n"
        "22078,1190339479"
    );
    auto CSVRStops = std::make_shared<CDSVReader>(stopsrc, ',');
    auto CSVRRoutes = std::make_shared<CDSVReader>(routesrc, ',');
    CCSVBusSystem bus(CSVRStops, CSVRRoutes);

    // 验证下标为 3 的停靠站的 ID 是否正确（假设 ID 类型为 int）
    EXPECT_EQ(bus.StopByIndex(3)->ID(), 22175);

    // 测试下标超过范围时返回 nullptr
    auto routesrc2 = std::make_shared<CStringDataSource>(
        "route,stop_id\n"
        "A,22258\n"
        "A,22169\n"
        "A,22000\n"
        "A,22005\n"
        "A,22007\n"
        "A,22011\n"
        "A,22031\n"
        "A,22033"
    );
    auto stopsrc2 = std::make_shared<CStringDataSource>(
        "stop_id,node_id\n"
        "22043,2849810514\n"
        "22358,2849805223\n"
        "22105,3954294407\n"
        "22175,5598639595\n"
        "22174,3119663186\n"
        "22177,2599137935\n"
        "22176,2607436578\n"
        "22078,1190339479"
    );
    auto CSVRStops2 = std::make_shared<CDSVReader>(stopsrc2, ',');
    auto CSVRRoutes2 = std::make_shared<CDSVReader>(routesrc2, ',');
    CCSVBusSystem bus2(CSVRStops2, CSVRRoutes2);
    EXPECT_EQ(bus2.StopByIndex(11), nullptr);

    // 测试下标为第一个元素
    auto routesrc4 = std::make_shared<CStringDataSource>(
        "route,stop_id\n"
        "A,22258\n"
        "A,22169\n"
        "A,22000\n"
        "A,22005\n"
        "A,22007\n"
        "A,22011\n"
        "A,22031\n"
        "A,22033"
    );
    auto stopsrc4 = std::make_shared<CStringDataSource>(
        "stop_id,node_id\n"
        "22043,2849810514\n"
        "22358,2849805223\n"
        "22105,3954294407\n"
        "22175,5598639595\n"
        "22174,3119663186\n"
        "22177,2599137935\n"
        "22176,2607436578\n"
        "22078,1190339479"
    );
    auto CSVRStops4 = std::make_shared<CDSVReader>(stopsrc4, ',');
    auto CSVRRoutes4 = std::make_shared<CDSVReader>(routesrc4, ',');
    CCSVBusSystem bus4(CSVRStops4, CSVRRoutes4);
    EXPECT_EQ(bus4.StopByIndex(0)->ID(), 22043);

    // 测试下标等于大小时返回 nullptr
    auto routesrc5 = std::make_shared<CStringDataSource>(
        "route,stop_id\n"
        "A,22258\n"
        "A,22169\n"
        "A,22000\n"
        "A,22005\n"
        "A,22007\n"
        "A,22011\n"
        "A,22031\n"
        "A,22033"
    );
    auto stopsrc5 = std::make_shared<CStringDataSource>(
        "stop_id,node_id\n"
        "22043,2849810514\n"
        "22358,2849805223\n"
        "22105,3954294407\n"
        "22175,5598639595\n"
        "22174,3119663186\n"
        "22177,2599137935\n"
        "22176,2607436578\n"
        "22078,1190339479"
    );
    auto CSVRStops5 = std::make_shared<CDSVReader>(stopsrc5, ',');
    auto CSVRRoutes5 = std::make_shared<CDSVReader>(routesrc5, ',');
    CCSVBusSystem bus5(CSVRStops5, CSVRRoutes5);
    EXPECT_EQ(bus5.StopByIndex(8), nullptr);
    EXPECT_EQ(bus5.StopByIndex(7)->ID(), 22078);
}
#include <gtest/gtest.h>
#include "DSVReader.h"
#include "DSVWriter.h"
#include "StringDataSource.h"
#include "StringDataSink.h"

class DSVReaderTest : public ::testing::Test {
    protected:
        std::shared_ptr<CStringDataSource> source;
        void SetUp() override {
            source = std::make_shared<CStringDataSource>("William,20,Davis\n");
        }
    };
    
// **测试 1：基本 CSV 解析**
TEST(DSVReaderTest, BasicCSVParsing) {
    std::string csv_data = "William,20,Davis\nAlice,30,New York\n";
    auto source = std::make_shared<CStringDataSource>(csv_data);
    CDSVReader reader(source, ',');

    std::vector<std::string> row;
    
    EXPECT_TRUE(reader.ReadRow(row));
    EXPECT_EQ(row.size(), 3);
    EXPECT_EQ(row[0], "William");
    EXPECT_EQ(row[1], "20");
    EXPECT_EQ(row[2], "Davis");

    EXPECT_TRUE(reader.ReadRow(row));
    EXPECT_EQ(row.size(), 3);
    EXPECT_EQ(row[0], "Alice");
    EXPECT_EQ(row[1], "30");
    EXPECT_EQ(row[2], "New York");

    EXPECT_FALSE(reader.ReadRow(row));
}

// **测试 2：支持带引号的 CSV 数据**
TEST(DSVReaderTest, QuotedStrings) {
    std::string csv_data = "\"William, Jr.\",20,Davis\n\"Alice, B.\",30,New York\n";
    auto source = std::make_shared<CStringDataSource>(csv_data);
    CDSVReader reader(source, ',');

    std::vector<std::string> row;

    EXPECT_TRUE(reader.ReadRow(row));
    EXPECT_EQ(row.size(), 3);
    EXPECT_EQ(row[0], "William, Jr.");
    EXPECT_EQ(row[1], "20");
    EXPECT_EQ(row[2], "Davis");

    EXPECT_TRUE(reader.ReadRow(row));
    EXPECT_EQ(row.size(), 3);
    EXPECT_EQ(row[0], "Alice, B.");
    EXPECT_EQ(row[1], "30");
    EXPECT_EQ(row[2], "New York");

    EXPECT_FALSE(reader.ReadRow(row));
}

// **测试 3：不同的分隔符**
TEST(DSVReaderTest, DifferentDelimiters) {
    std::string csv_data = "William|20|Davis\nAlice|30|New York\n";
    auto source = std::make_shared<CStringDataSource>(csv_data);
    CDSVReader reader(source, '|');

    std::vector<std::string> row;

    EXPECT_TRUE(reader.ReadRow(row));
    EXPECT_EQ(row.size(), 3);
    EXPECT_EQ(row[0], "William");
    EXPECT_EQ(row[1], "20");
    EXPECT_EQ(row[2], "Davis");

    EXPECT_TRUE(reader.ReadRow(row));
    EXPECT_EQ(row.size(), 3);
    EXPECT_EQ(row[0], "Alice");
    EXPECT_EQ(row[1], "30");
    EXPECT_EQ(row[2], "New York");

    EXPECT_FALSE(reader.ReadRow(row));
}

// **测试 4：写入基本 CSV**
TEST(DSVWriterTest, BasicCSVWriting) {
    auto sink = std::make_shared<CStringDataSink>();
    CDSVWriter writer(sink, ',', false);

    std::vector<std::string> row1 = {"William", "20", "Davis"};
    std::vector<std::string> row2 = {"Alice", "30", "New York"};

    EXPECT_TRUE(writer.WriteRow(row1));
    EXPECT_TRUE(writer.WriteRow(row2));

    std::string expected = "William,20,Davis\nAlice,30,New York\n";
    EXPECT_EQ(sink->String(), expected);
}

// **测试 5：写入带引号的 CSV**
TEST(DSVWriterTest, QuotedCSVWriting) {
    auto sink = std::make_shared<CStringDataSink>();
    CDSVWriter writer(sink, ',', true);

    std::vector<std::string> row1 = {"William, Jr.", "20", "Davis"};
    std::vector<std::string> row2 = {"Alice, B.", "30", "New York"};

    EXPECT_TRUE(writer.WriteRow(row1));
    EXPECT_TRUE(writer.WriteRow(row2));

    std::string expected = "\"William, Jr.\",\"20\",\"Davis\"\n\"Alice, B.\",\"30\",\"New York\"\n";
    EXPECT_EQ(sink->String(), expected);
}

// **测试 6：写入不同分隔符**
TEST(DSVWriterTest, DifferentDelimiters) {
    auto sink = std::make_shared<CStringDataSink>();
    CDSVWriter writer(sink, '|', false);

    std::vector<std::string> row1 = {"William", "20", "Davis"};
    std::vector<std::string> row2 = {"Alice", "30", "New York"};

    EXPECT_TRUE(writer.WriteRow(row1));
    EXPECT_TRUE(writer.WriteRow(row2));

    std::string expected = "William|20|Davis\nAlice|30|New York\n";
    EXPECT_EQ(sink->String(), expected);
}


#include <gtest/gtest.h>
#include "StringUtils.h"

TEST(StringUtilsTest, SliceTest){

    EXPECT_EQ(StringUtils::Slice("yolking", 2, 5), "lki");
    EXPECT_EQ(StringUtils::Slice("munning", -6, -2), "unni");
    EXPECT_EQ(StringUtils::Slice("test", 10, 15), "");          // 索引超范围
    EXPECT_EQ(StringUtils::Slice("example", -10, 10), "example"); // 负索引超范围
    EXPECT_EQ(StringUtils::Slice("", 0, 5), "");               // 空字符串
    EXPECT_EQ(StringUtils::Slice("nowaytogo", 3, 3), "");
    EXPECT_EQ(StringUtils::Slice("outliers", -7, 7), "utlier");

}

TEST(StringUtilsTest, Capitalize){
    EXPECT_EQ(StringUtils::Capitalize("donk"), "Donk");
    EXPECT_EQ(StringUtils::Capitalize("NIKO"), "Niko");
    EXPECT_EQ(StringUtils::Capitalize("heavyGod"), "Heavygod");
    EXPECT_EQ(StringUtils::Capitalize(""), "");
    EXPECT_EQ(StringUtils::Capitalize("666dom"), "666dom");  // 数字开头
    EXPECT_EQ(StringUtils::Capitalize("!specialc"), "!specialc");  // 特殊字符开头
    EXPECT_EQ(StringUtils::Capitalize("    "), "    ");      // 空白字符

}

TEST(StringUtilsTest, Upper){
    EXPECT_EQ(StringUtils::Upper("sweatdream"), "SWEATDREAM");     
    EXPECT_EQ(StringUtils::Upper("ECS34100"), "ECS34100");     
    EXPECT_EQ(StringUtils::Upper("030"), "030");
    EXPECT_EQ(StringUtils::Upper(""), "");
    EXPECT_EQ(StringUtils::Upper("peach pie"), "PEACH PIE"); 
    EXPECT_EQ(StringUtils::Upper("hello666"), "HELLO666");  // 包含数字 numbers
    EXPECT_EQ(StringUtils::Upper("!$#"), "!$#");         // 特殊字符 special characters


}

TEST(StringUtilsTest, Lower){
    EXPECT_EQ(StringUtils::Lower("GRAPEFRUIT"), "grapefruit");
    EXPECT_EQ(StringUtils::Lower("ChErrIeS"), "cherries");
    EXPECT_EQ(StringUtils::Lower("666"), "666"); 
    EXPECT_EQ(StringUtils::Lower(""), ""); 
    EXPECT_EQ(StringUtils::Lower("loki Loki"), "loki loki");
    EXPECT_EQ(StringUtils::Lower("HELLO123"), "hello123"); // 包含数字
    EXPECT_EQ(StringUtils::Lower("@#$"), "@#$");         // 特殊字符
}

TEST(StringUtilsTest, LStrip){
    EXPECT_EQ(StringUtils::LStrip("   left"), "left");
    EXPECT_EQ(StringUtils::LStrip("left2   "), "left2   ");
    EXPECT_EQ(StringUtils::LStrip("   "), "");
    EXPECT_EQ(StringUtils::LStrip("nothing"), "nothing");
    EXPECT_EQ(StringUtils::LStrip("\n\t rightside"), "rightside");
}

TEST(StringUtilsTest, RStrip){
    EXPECT_EQ(StringUtils::RStrip("   loki"), "   loki");
    EXPECT_EQ(StringUtils::RStrip("loki   "), "loki");
    EXPECT_EQ(StringUtils::RStrip("   "), "");
    EXPECT_EQ(StringUtils::RStrip("loki"), "loki");
    EXPECT_EQ(StringUtils::RStrip("loki \n\t"), "loki");
}

TEST(StringUtilsTest, Strip){
    EXPECT_EQ(StringUtils::Strip("   mita   "), "mita");
    EXPECT_EQ(StringUtils::Strip("mita"), "mita");
    EXPECT_EQ(StringUtils::Strip("   "), "");
    EXPECT_EQ(StringUtils::Strip("\n\t mita \n\t"), "mita");
    EXPECT_EQ(StringUtils::Strip("   666   "), "666");          // 包含数字
    EXPECT_EQ(StringUtils::Strip("   si ki   "), "si ki");
    EXPECT_EQ(StringUtils::Strip("   ###   "), "###");          // 包含特殊字符
}

TEST(StringUtilsTest, Center){
    EXPECT_EQ(StringUtils::Center("donk", 10, '-'), "---donk---");
    EXPECT_EQ(StringUtils::Center("donks", 11, '*'), "***donks***");
    EXPECT_EQ(StringUtils::Center("donk", 5, ' '), "donk ");
    EXPECT_EQ(StringUtils::Center("", 5, '_'), "_____");
    EXPECT_EQ(StringUtils::Center("donk", 0, ' '), "donk");
}

TEST(StringUtilsTest, LJust){
    EXPECT_EQ(StringUtils::LJust("donk", 8, '-'), "donk----");
    EXPECT_EQ(StringUtils::LJust("donk", 4, '*'), "donk");
    EXPECT_EQ(StringUtils::LJust("", 6, '.'), "......");
    EXPECT_EQ(StringUtils::LJust("donk", 0, ' '), "donk");
    EXPECT_EQ(StringUtils::LJust("donk", 3, '-'), "donk");
}

TEST(StringUtilsTest, RJust){
    EXPECT_EQ(StringUtils::RJust("donk", 9, '-'), "-----donk");
    EXPECT_EQ(StringUtils::RJust("donk", 4, '*'), "donk");
    EXPECT_EQ(StringUtils::RJust("donk", 0, ' '), "donk");
    EXPECT_EQ(StringUtils::RJust("donk", 3, '-'), "donk");
}

TEST(StringUtilsTest, Replace){
    EXPECT_EQ(StringUtils::Replace("xqc stream", "xqc", "water"), "water stream");
    EXPECT_EQ(StringUtils::Replace("zzzzz", "z", "b"), "bbbbb");
    EXPECT_EQ(StringUtils::Replace("grape", "x", "y"), "grape"); // non-existent charac
    EXPECT_EQ(StringUtils::Replace("", "b", "c"), "");
}

TEST(StringUtilsTest, Split){
    EXPECT_EQ(StringUtils::Split("six seven eight", " "), std::vector<std::string>({"six", "seven", "eight"}));
    EXPECT_EQ(StringUtils::Split("w;x;c", ";"), std::vector<std::string>({"w", "x", "c"}));
    EXPECT_EQ(StringUtils::Split("xqz", "w"), std::vector<std::string>({"xqz"}));
    EXPECT_EQ(StringUtils::Split("", "w"), std::vector<std::string>({}));
    EXPECT_EQ(StringUtils::Split("", ""), std::vector<std::string>({}));
    EXPECT_EQ(StringUtils::Split("a,b,c", ";"), std::vector<std::string>({"a,b,c"}));
    EXPECT_EQ(StringUtils::Split("ECS", ""), std::vector<std::string>({"ECS"}));
}


TEST(StringUtilsTest, Join) {
    // **空字符串分隔符**
    EXPECT_EQ(StringUtils::Join("", {}), "");          // 空 vector，返回空字符串
    EXPECT_EQ(StringUtils::Join("", {"a", "b", "c"}), "abc"); // 分隔符为空，连接所有字符

    // ** 单个元素**
    EXPECT_EQ(StringUtils::Join(";", {"brown"}), "brown"); // 只有一个元素，不应加分隔符
    EXPECT_EQ(StringUtils::Join(",", {"a"}), "a");  //  单元素，不加分隔符

    // ** 标准拼接**
    EXPECT_EQ(StringUtils::Join("-", {"x", "q", "c"}), "x-q-c"); // 
    EXPECT_EQ(StringUtils::Join("***", {"grape", "melon"}), "grape***melon"); // ✅ 使用 `***` 连接
    EXPECT_EQ(StringUtils::Join(";", {"apple", "banana", "cherry"}), "apple;banana;cherry"); // ✅ 多个单词

    // ** 处理特殊情况**
    EXPECT_EQ(StringUtils::Join(",", {}), ""); // 
    EXPECT_EQ(StringUtils::Join(" ", {"Hello", "World"}), "Hello World"); // 空格分隔
    EXPECT_EQ(StringUtils::Join("\n", {"Line1", "Line2", "Line3"}), "Line1\nLine2\nLine3"); // 换行符分隔
    EXPECT_EQ(StringUtils::Join("/", {"", "home", "user", "docs"}), "/home/user/docs"); // 处理前导 `""`
    EXPECT_EQ(StringUtils::Join("/", {"root", "", "etc"}), "root//etc"); // 处理中间 `""`
}


TEST(StringUtilsTest, ExpandTabs) {
    EXPECT_EQ(StringUtils::ExpandTabs("extab extab", 4), "extab extab");
    EXPECT_EQ(StringUtils::ExpandTabs("extab\textab", 4), "extab   extab");
    EXPECT_EQ(StringUtils::ExpandTabs("\tfresh\tfruit", 4), "    fresh   fruit");
    EXPECT_EQ(StringUtils::ExpandTabs("fresh\tfruit", 6), "fresh fruit");
    EXPECT_EQ(StringUtils::ExpandTabs("x\ty\tz", 4), "x   y   z");
    EXPECT_EQ(StringUtils::ExpandTabs("test\tcase", 0), "testcase");     // tabsize 为 0
    EXPECT_EQ(StringUtils::ExpandTabs("test\tcase", -4), "testcase");    // tabsize 为负
    EXPECT_EQ(StringUtils::ExpandTabs("", 4), "");                       // 空字符串
}

TEST(StringUtilsTest, EditDistance){
    EXPECT_EQ(StringUtils::EditDistance("", ""), 0);
    EXPECT_EQ(StringUtils::EditDistance("pear", ""), 4);
    EXPECT_EQ(StringUtils::EditDistance("", "plum"), 4);
    EXPECT_EQ(StringUtils::EditDistance("peach", "peach"), 0);
    EXPECT_EQ(StringUtils::EditDistance("Peach", "peach", true), 0);
    EXPECT_EQ(StringUtils::EditDistance("apple", "apricot"), 5);
    EXPECT_EQ(StringUtils::EditDistance("Test", "test", false), 1); // 大小写敏感
    EXPECT_EQ(StringUtils::EditDistance("sdad", "daws"), 3);       // 完全不同的字符串
    EXPECT_EQ(StringUtils::EditDistance("a", "abc"), 2);  // 一个字符串是另一个的子串
}
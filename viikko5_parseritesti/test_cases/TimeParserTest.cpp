#include <gtest/gtest.h>
#include "../TimeParser.h"

// Test suite: TimeParserTest
TEST(TimeParserTest, TestCaseCorrectTime) {

    // Note that this test fails on purpose!!

    // Test with correct time string
    char time_test[] = "141205";
    ASSERT_EQ(time_parse(time_test), 725);
}

TEST(TimeParserTest, TestCaseInvalidFormat) {

    char short_str[] = "12345";
    char long_str[] = "1234567";
    char alpha_str[] = "12a456";

    EXPECT_EQ(time_parse(short_str), TIME_LEN_ERROR);
    EXPECT_EQ(time_parse(long_str), TIME_LEN_ERROR);
    EXPECT_EQ(time_parse(alpha_str), TIME_LEN_ERROR);

}

TEST(TimeParserTest, TestCaseInvalidValues) {

    char invalid_h[] = "240000";
    char invalid_m[] = "006000";
    char invalid_s[] = "000060";

    EXPECT_EQ(time_parse(invalid_h), TIME_VALUE_ERROR);
    EXPECT_EQ(time_parse(invalid_m), TIME_VALUE_ERROR);
    EXPECT_EQ(time_parse(invalid_s), TIME_VALUE_ERROR);

}
// https://google.github.io/googletest/reference/testing.html
// https://google.github.io/googletest/reference/assertions.html

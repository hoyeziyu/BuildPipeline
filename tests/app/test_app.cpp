#include <app/run.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>

class AppLogTest : public testing::Test {
   protected:
    const std::string log_filename{"app_log.txt"};

    void SetUp() override { std::filesystem::remove(log_filename); }

    void TearDown() override { std::filesystem::remove(log_filename); }
};

TEST_F(AppLogTest, RunAppReturnsSuccess) { EXPECT_EQ(run_app(0, nullptr), 0); }

TEST_F(AppLogTest, LogsStartupMessageToFile) {
    ASSERT_EQ(run_app(0, nullptr), 0);

    std::ifstream log_file(log_filename);
    ASSERT_TRUE(log_file.is_open());

    std::string contents((std::istreambuf_iterator<char>(log_file)),
                         std::istreambuf_iterator<char>());
    EXPECT_THAT(contents, testing::HasSubstr("App starting up"));
    EXPECT_THAT(contents, testing::HasSubstr("modular Greeter library"));
}

TEST_F(AppLogTest, SecondRunStillLogs) {
    ASSERT_EQ(run_app(0, nullptr), 0);
    ASSERT_EQ(run_app(0, nullptr), 0);

    std::ifstream log_file(log_filename);
    ASSERT_TRUE(log_file.is_open());
    std::string contents((std::istreambuf_iterator<char>(log_file)),
                         std::istreambuf_iterator<char>());
    EXPECT_THAT(contents, testing::HasSubstr("App starting up"));
}

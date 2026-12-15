#include <greeter/Greeter.h>
#include <gtest/gtest.h>

#include <string>
#include <utility>

TEST(GreeterAPITests, GetGreetingReturnsCorrectString) {
    const std::string expected{
        "Hello from the modular Greeter library! the modular Greeting Library"};

    EXPECT_EQ(get_greeting(), expected);
}

// A test fixture for Greeter tests (class under test constructed once per
// test).
class GreeterTest : public testing::Test {
   protected:
    Greeter my_greeter;
};

TEST_F(GreeterTest, GreetReturnsCorrectString) {
    EXPECT_EQ(my_greeter.greet(), "Hello from the Greeter class!");
}

TEST_F(GreeterTest, GreetIsStableAcrossCalls) {
    EXPECT_EQ(my_greeter.greet(), my_greeter.greet());
}

class PublicGreetingTest
    : public testing::TestWithParam<std::pair<std::string, std::string>> {};

TEST_P(PublicGreetingTest, MatchesExpected) {
    EXPECT_EQ(GetParam().first, GetParam().second);
}

INSTANTIATE_TEST_SUITE_P(
    KnownGreetings, PublicGreetingTest,
    testing::Values(std::make_pair(get_greeting(),
                                   "Hello from the modular Greeter library! "
                                   "the modular Greeting Library"),
                    std::make_pair(Greeter{}.greet(),
                                   "Hello from the Greeter class!")));

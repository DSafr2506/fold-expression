#include "gtest/gtest.h"
#include "base_interface.hpp"
#include <tuple>
#include <string>
#include <vector>

TEST(ForEachInTupleTest, AppliesFunctionToAllElements) {
    auto my_tuple = std::make_tuple(1, 2.5, std::string("Test"));
    int call_count = 0;
    int sum = 0;

    auto counter_and_summer = [&](const auto& value) {
        call_count++;
       
        if constexpr (std::is_integral_v<std::decay_t<decltype(value)>>) {
            sum += value;
        }
    };

    for_each_in_tuple(my_tuple, counter_and_summer);

    EXPECT_EQ(call_count, 3);

    EXPECT_EQ(sum, 1);
}

TEST(ForEachInTupleTest, WorksWithConstTuple) {
    const auto my_tuple = std::make_tuple(10, 20, 30);
    int sum = 0;

    auto summer = [&](const auto& value) {
        sum += value;
    };

    for_each_in_tuple(my_tuple, summer);
    EXPECT_EQ(sum, 60);
}

TEST(ForEachInTupleTest, WorksWithMutableTuple) {
    auto my_tuple = std::make_tuple(1, 2, 3);
    int multiplier = 2;

    auto multiply = [&](auto& value) {
        value *= multiplier;
    };

    for_each_in_tuple(my_tuple, multiply);
    
    EXPECT_EQ(std::get<0>(my_tuple), 2);
    EXPECT_EQ(std::get<1>(my_tuple), 4);
    EXPECT_EQ(std::get<2>(my_tuple), 6);
}

TEST(ForEachInTupleTest, WorksWithRvalueTuple) {
    int call_count = 0;
    
    auto counter = [&](const auto& value) {
        call_count++;
    };

    for_each_in_tuple(std::make_tuple(1, 2.0, std::string("test")), counter);
    EXPECT_EQ(call_count, 3);
}

TEST(ForEachInTupleTest, WorksWithEmptyTuple) {
    auto empty_tuple = std::make_tuple();
    int call_count = 0;

    auto counter = [&](const auto& value) {
        call_count++;
    };

    for_each_in_tuple(empty_tuple, counter);
    EXPECT_EQ(call_count, 0);
}

TEST(ForEachInTupleTest, WorksWithHeterogeneousTypes) {
    auto my_tuple = std::make_tuple(42, 3.14, std::string("hello"), true);
    std::vector<std::string> results;

    auto collector = [&](const auto& value) {
        if constexpr (std::is_same_v<std::decay_t<decltype(value)>, int>) {
            results.push_back("int");
        } else if constexpr (std::is_same_v<std::decay_t<decltype(value)>, double>) {
            results.push_back("double");
        } else if constexpr (std::is_same_v<std::decay_t<decltype(value)>, std::string>) {
            results.push_back("string");
        } else if constexpr (std::is_same_v<std::decay_t<decltype(value)>, bool>) {
            results.push_back("bool");
        }
    };

    for_each_in_tuple(my_tuple, collector);
    
    EXPECT_EQ(results.size(), 4);
    EXPECT_EQ(results[0], "int");
    EXPECT_EQ(results[1], "double");
    EXPECT_EQ(results[2], "string");
    EXPECT_EQ(results[3], "bool");
}

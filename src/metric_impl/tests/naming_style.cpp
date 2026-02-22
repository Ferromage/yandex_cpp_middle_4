#include "metric_impl/naming_style.hpp"

#include <gtest/gtest.h>

using namespace std::string_literals;

namespace analyzer::metric::metric_impl {

TEST(NamingStyleMetric, CheckFiles) {
    const auto kUnknown = "Unknown"s;
    const auto kSnakeCase = "Snake Case"s;
    const auto kPascalCase = "Pascal Case"s;
    const auto kCamelCase = "Camel Case"s;
    const auto kLowerCase = "Lower Case"s;

    {
        function::Function func;
        func.name = "qwerty";
        const auto metric = std::make_unique<NamingStyleMetric>()->Calculate(func);
        EXPECT_EQ(std::get<1>(metric.value), kLowerCase);
    }    
    {
        function::Function func;
        func.name = "snake_case";
        const auto metric = std::make_unique<NamingStyleMetric>()->Calculate(func);
        EXPECT_EQ(std::get<1>(metric.value), kSnakeCase);
    }
    {
        function::Function func;
        func.name = "PascalCase";
        const auto metric = std::make_unique<NamingStyleMetric>()->Calculate(func);
        EXPECT_EQ(std::get<1>(metric.value), kPascalCase);
    }
    {
        function::Function func;
        func.name = "camelCase";
        const auto metric = std::make_unique<NamingStyleMetric>()->Calculate(func);
        EXPECT_EQ(std::get<1>(metric.value), kCamelCase);
    }
    {
        function::Function func;
        func.name = "un-known";
        const auto metric = std::make_unique<NamingStyleMetric>()->Calculate(func);
        EXPECT_EQ(std::get<1>(metric.value), kUnknown);
    }
}

}  // namespace analyzer::metric::metric_impl

#include "metric_impl/parameters_count.hpp"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

TEST(CountParametersMetric, CheckFiles) {
    {
        function::Function func;
        func.ast = analyzer::file::File("comments.py").ast;
        const auto metric = std::make_unique<CountParametersMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 3);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("exceptions.py").ast;
        const auto metric = std::make_unique<CountParametersMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 0);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("if.py").ast;
        const auto metric = std::make_unique<CountParametersMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 1);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("loops.py").ast;
        const auto metric = std::make_unique<CountParametersMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 1);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("many_lines.py").ast;
        const auto metric = std::make_unique<CountParametersMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 0);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("many_parameters.py").ast;
        const auto metric = std::make_unique<CountParametersMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 5);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("match_case.py").ast;
        const auto metric = std::make_unique<CountParametersMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 1);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("nested_if.py").ast;
        const auto metric = std::make_unique<CountParametersMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 2);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("simple.py").ast;
        const auto metric = std::make_unique<CountParametersMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 0);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("ternary.py").ast;
        const auto metric = std::make_unique<CountParametersMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 1);
    }
}

}  // namespace analyzer::metric::metric_impl

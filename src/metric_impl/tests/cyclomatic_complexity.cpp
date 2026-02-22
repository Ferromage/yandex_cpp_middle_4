#include "metric_impl/cyclomatic_complexity.hpp"
#include "file.hpp"

#include <gtest/gtest.h>

namespace analyzer::metric::metric_impl {

TEST(CyclomaticComplexityMetric, CheckFiles) {
    {
        function::Function func;
        func.ast = analyzer::file::File("comments.py").ast;
        const auto metric = std::make_unique<CyclomaticComplexityMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 1);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("exceptions.py").ast;
        const auto metric = std::make_unique<CyclomaticComplexityMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 4);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("if.py").ast;
        const auto metric = std::make_unique<CyclomaticComplexityMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 2);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("loops.py").ast;
        const auto metric = std::make_unique<CyclomaticComplexityMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 4);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("many_lines.py").ast;
        const auto metric = std::make_unique<CyclomaticComplexityMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 2);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("many_parameters.py").ast;
        const auto metric = std::make_unique<CyclomaticComplexityMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 2);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("match_case.py").ast;
        const auto metric = std::make_unique<CyclomaticComplexityMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 4);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("nested_if.py").ast;
        const auto metric = std::make_unique<CyclomaticComplexityMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 5);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("simple.py").ast;
        const auto metric = std::make_unique<CyclomaticComplexityMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 2);
    }
    {
        function::Function func;
        func.ast = analyzer::file::File("ternary.py").ast;
        const auto metric = std::make_unique<CyclomaticComplexityMetric>()->Calculate(func);
        EXPECT_EQ(std::get<0>(metric.value), 3);
    }
}

}  // namespace analyzer::metric::metric_impl

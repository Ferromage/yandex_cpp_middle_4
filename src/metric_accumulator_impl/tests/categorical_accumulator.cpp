#include "metric_accumulator_impl/categorical_accumulator.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(CategoricalAccumulator, CheckSum) {
    {
        auto ptr = std::make_unique<CategoricalAccumulator>();
        metric::MetricResult metric;
        metric.value = std::string("str1");
        ptr->Accumulate(metric);
        ptr->Finalize();
        const auto& res = ptr->Get();
        EXPECT_EQ(res.at("str1"), 1);
    }
    {
        auto ptr = std::make_unique<CategoricalAccumulator>();
        metric::MetricResult metric;
        metric.value = std::string("str1");
        ptr->Accumulate(metric);
        metric.value = std::string("str2");
        ptr->Accumulate(metric);
        ptr->Finalize();
        const auto& res = ptr->Get();
        EXPECT_EQ(res.at("str1"), 1);
        EXPECT_EQ(res.at("str2"), 1);
    }
    {
        auto ptr = std::make_unique<CategoricalAccumulator>();
        metric::MetricResult metric;
        metric.value = std::string("str1");
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        ptr->Finalize();
        const auto& res = ptr->Get();
        EXPECT_EQ(res.at("str1"), 2);
    }
    {
        auto ptr = std::make_unique<CategoricalAccumulator>();
        metric::MetricResult metric;
        metric.value = std::string("str1");
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        metric.value = std::string("str2");
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        ptr->Finalize();
        const auto& res = ptr->Get();
        EXPECT_EQ(res.at("str1"), 2);
        EXPECT_EQ(res.at("str1"), 2);
    }
}

TEST(CategoricalAccumulator, CheckEmpty) {
    auto ptr = std::make_unique<CategoricalAccumulator>();
    ptr->Finalize();
    EXPECT_TRUE(ptr->Get().empty());
}

TEST(CategoricalAccumulator, CheckNonFinalize) {
    {
        auto ptr = std::make_unique<CategoricalAccumulator>();
        EXPECT_THROW(ptr->Get(), std::exception);
    }
    {
        auto ptr = std::make_unique<CategoricalAccumulator>();
        metric::MetricResult metric;
        metric.value = std::string("str1");
        ptr->Accumulate(metric);
        EXPECT_THROW(ptr->Get(), std::exception);
    }
}

TEST(CategoricalAccumulator, CheckUnsupportedType) {
    auto ptr = std::make_unique<CategoricalAccumulator>();
    metric::MetricResult metric;
    metric.value = 123;
    EXPECT_THROW(ptr->Accumulate(metric), std::exception);
}

TEST(CategoricalAccumulator, CheckReset) {
    auto ptr = std::make_unique<CategoricalAccumulator>();
    metric::MetricResult metric;        
    metric.value = std::string("str1");
    ptr->Accumulate(metric);
    ptr->Finalize();
    ptr->Reset();
    EXPECT_THROW(ptr->Get(), std::exception);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test


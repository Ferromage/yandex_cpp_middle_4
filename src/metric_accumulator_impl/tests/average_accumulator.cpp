#include "metric_accumulator_impl/average_accumulator.hpp"

#include <cmath>
#include <gtest/gtest.h>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {
    
using namespace analyzer::metric_accumulator::metric_accumulator_impl;

TEST(AverageAccumulator, CheckSum) {
    {
        metric::MetricResult metric;
        metric.value = 1;
        auto ptr = std::make_unique<AverageAccumulator>();
        ptr->Accumulate(metric);
        ptr->Finalize();
        EXPECT_DOUBLE_EQ(ptr->Get(), 1.0);
    }
    {
        metric::MetricResult metric;
        metric.value = 1;
        auto ptr = std::make_unique<AverageAccumulator>();
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        ptr->Finalize();
        EXPECT_DOUBLE_EQ(ptr->Get(), 1.0);
    }
    {
        metric::MetricResult metric;
        metric.value = 1;
        auto ptr = std::make_unique<AverageAccumulator>();
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        ptr->Finalize();
        EXPECT_DOUBLE_EQ(ptr->Get(), 1.0);
    }
    {
        metric::MetricResult metric;
        metric.value = 2;
        auto ptr = std::make_unique<AverageAccumulator>();
        ptr->Accumulate(metric);
        ptr->Finalize();
        EXPECT_DOUBLE_EQ(ptr->Get(), 2.0);
    }
    {
        metric::MetricResult metric;
        metric.value = 2;
        auto ptr = std::make_unique<AverageAccumulator>();
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        ptr->Finalize();
        EXPECT_DOUBLE_EQ(ptr->Get(), 2.0);
    }
}

TEST(AverageAccumulator, CheckZero) {
    metric::MetricResult metric;
    metric.value = 0;
    auto ptr = std::make_unique<AverageAccumulator>();
    ptr->Accumulate(metric);
    ptr->Finalize();
    EXPECT_DOUBLE_EQ(ptr->Get(), 0.0);
}

TEST(AverageAccumulator, CheckUnsupportedType) {
    metric::MetricResult metric;
    metric.value = std::string("str");
    auto ptr = std::make_unique<AverageAccumulator>();
    EXPECT_THROW(ptr->Accumulate(metric), std::exception);
}

TEST(AverageAccumulator, CheckEmpty) {    
    auto ptr = std::make_unique<AverageAccumulator>();
    EXPECT_THROW(ptr->Get(), std::exception);
}

TEST(AverageAccumulator, CheckReset) {
    metric::MetricResult metric;
    metric.value = 10;
    auto ptr = std::make_unique<AverageAccumulator>();
    ptr->Accumulate(metric);
    ptr->Reset();
    EXPECT_THROW(ptr->Get(), std::exception);    
}

TEST(AverageAccumulator, CheckNonFinalize) {
    metric::MetricResult metric;
    metric.value = 10;
    auto ptr = std::make_unique<AverageAccumulator>();
    ptr->Accumulate(metric);
    EXPECT_THROW(ptr->Get(), std::exception);
}

TEST(AverageAccumulator, CheckIsNan) {
    auto ptr = std::make_unique<AverageAccumulator>();
    ptr->Finalize();
    EXPECT_TRUE(std::isnan(ptr->Get()));
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test

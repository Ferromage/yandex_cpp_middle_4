#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include <gtest/gtest.h>

#include <cmath>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(SumAverageAccumulator, CheckSum) {
    {
        metric::MetricResult metric;
        metric.value = 1;
        auto ptr = std::make_unique<SumAverageAccumulator>();
        ptr->Accumulate(metric);
        ptr->Finalize();
        const auto res = ptr->Get();
        EXPECT_EQ(res.sum, 1);
        EXPECT_DOUBLE_EQ(res.average, 1.0);
    }
    {
        metric::MetricResult metric;
        metric.value = 1;
        auto ptr = std::make_unique<SumAverageAccumulator>();
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        ptr->Finalize();
        const auto res = ptr->Get();
        EXPECT_EQ(res.sum, 2);
        EXPECT_DOUBLE_EQ(res.average, 1.0);
    }
    {
        metric::MetricResult metric;
        metric.value = 1;
        auto ptr = std::make_unique<SumAverageAccumulator>();
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        ptr->Finalize();
        const auto res = ptr->Get();
        EXPECT_EQ(res.sum, 3);
        EXPECT_DOUBLE_EQ(res.average, 1.0);
    }
    {
        metric::MetricResult metric;
        metric.value = 2;
        auto ptr = std::make_unique<SumAverageAccumulator>();
        ptr->Accumulate(metric);
        ptr->Finalize();
        const auto res = ptr->Get();
        EXPECT_EQ(res.sum, 2);
        EXPECT_DOUBLE_EQ(res.average, 2.0);
    }
    {
        metric::MetricResult metric;
        metric.value = 2;
        auto ptr = std::make_unique<SumAverageAccumulator>();
        ptr->Accumulate(metric);
        ptr->Accumulate(metric);
        ptr->Finalize();
        const auto res = ptr->Get();
        EXPECT_EQ(res.sum, 4);
        EXPECT_DOUBLE_EQ(res.average, 2.0);
    }
}

TEST(SumAverageAccumulator, CheckZero) {
    metric::MetricResult metric;
    metric.value = 0;
    auto ptr = std::make_unique<SumAverageAccumulator>();
    ptr->Accumulate(metric);
    ptr->Finalize();
    const auto res = ptr->Get();
    EXPECT_EQ(res.sum, 0);
    EXPECT_DOUBLE_EQ(res.average, 0.0);
}

TEST(SumAverageAccumulator, CheckUnsupportedType) {
    metric::MetricResult metric;
    metric.value = std::string("str");
    auto ptr = std::make_unique<SumAverageAccumulator>();
    EXPECT_THROW(ptr->Accumulate(metric), std::exception);
}

TEST(SumAverageAccumulator, CheckEmpty) {    
    auto ptr = std::make_unique<SumAverageAccumulator>();
    EXPECT_THROW(ptr->Get(), std::exception);
}

TEST(SumAverageAccumulator, CheckReset) {
    metric::MetricResult metric;
    metric.value = 10;
    auto ptr = std::make_unique<SumAverageAccumulator>();
    ptr->Accumulate(metric);
    ptr->Reset();
    EXPECT_THROW(ptr->Get(), std::exception);    
}

TEST(SumAverageAccumulator, CheckNonFinalize) {
    metric::MetricResult metric;
    metric.value = 10;
    auto ptr = std::make_unique<SumAverageAccumulator>();
    ptr->Accumulate(metric);
    EXPECT_THROW(ptr->Get(), std::exception);
}

TEST(SumAverageAccumulator, CheckIsNan) {
    auto ptr = std::make_unique<SumAverageAccumulator>();
    ptr->Finalize();
    const auto res = ptr->Get();
    EXPECT_EQ(res.sum, 0);
    EXPECT_TRUE(std::isnan(res.average));
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test

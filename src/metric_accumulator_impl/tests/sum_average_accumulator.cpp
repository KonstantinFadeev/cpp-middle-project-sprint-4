#include "metric_accumulator_impl/sum_average_accumulator.hpp"

#include <gtest/gtest.h>

#include <cmath>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(SumAverageAccumulator, SingleValue) {
    SumAverageAccumulator acc;
    metric::MetricResult result{"test", 10};

    acc.Accumulate(result);
    acc.Finalize();

    auto [sum, average] = acc.Get();
    EXPECT_EQ(sum, 10);
    EXPECT_DOUBLE_EQ(average, 10.0);
}

TEST(SumAverageAccumulator, MultipleValues) {
    SumAverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", 10});
    acc.Accumulate(metric::MetricResult{"test", 20});
    acc.Accumulate(metric::MetricResult{"test", 30});
    acc.Finalize();

    auto [sum, average] = acc.Get();
    EXPECT_EQ(sum, 60);
    EXPECT_DOUBLE_EQ(average, 20.0);
}

TEST(SumAverageAccumulator, ZeroValue) {
    SumAverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", 0});
    acc.Accumulate(metric::MetricResult{"test", 0});
    acc.Finalize();

    auto [sum, average] = acc.Get();
    EXPECT_EQ(sum, 0);
    EXPECT_DOUBLE_EQ(average, 0.0);
}

TEST(SumAverageAccumulator, NegativeValues) {
    SumAverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", -10});
    acc.Accumulate(metric::MetricResult{"test", -20});
    acc.Finalize();

    auto [sum, average] = acc.Get();
    EXPECT_EQ(sum, -30);
    EXPECT_DOUBLE_EQ(average, -15.0);
}

TEST(SumAverageAccumulator, MixedValues) {
    SumAverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", -10});
    acc.Accumulate(metric::MetricResult{"test", 10});
    acc.Accumulate(metric::MetricResult{"test", 5});
    acc.Finalize();

    auto [sum, average] = acc.Get();
    EXPECT_EQ(sum, 5);
    EXPECT_DOUBLE_EQ(average, 5.0 / 3.0);
}

TEST(SumAverageAccumulator, GetBeforeFinalizeThrows) {
    SumAverageAccumulator acc;
    acc.Accumulate(metric::MetricResult{"test", 10});

    EXPECT_THROW(acc.Get(), std::runtime_error);
}

TEST(SumAverageAccumulator, ResetWorks) {
    SumAverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", 10});
    acc.Accumulate(metric::MetricResult{"test", 20});
    acc.Finalize();

    auto [sum1, avg1] = acc.Get();
    EXPECT_EQ(sum1, 30);
    EXPECT_DOUBLE_EQ(avg1, 15.0);

    acc.Reset();
    acc.Accumulate(metric::MetricResult{"test", 50});
    acc.Finalize();

    auto [sum2, avg2] = acc.Get();
    EXPECT_EQ(sum2, 50);
    EXPECT_DOUBLE_EQ(avg2, 50.0);
}

TEST(SumAverageAccumulator, LargeValues) {
    SumAverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", 1000000});
    acc.Accumulate(metric::MetricResult{"test", 2000000});
    acc.Accumulate(metric::MetricResult{"test", 3000000});
    acc.Finalize();

    auto [sum, average] = acc.Get();
    EXPECT_EQ(sum, 6000000);
    EXPECT_DOUBLE_EQ(average, 2000000.0);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test

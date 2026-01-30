#include "metric_accumulator_impl/average_accumulator.hpp"

#include <gtest/gtest.h>

#include <cmath>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(AverageAccumulator, SingleValue) {
    AverageAccumulator acc;
    metric::MetricResult result{"test", 10};

    acc.Accumulate(result);
    acc.Finalize();

    EXPECT_DOUBLE_EQ(acc.Get(), 10.0);
}

TEST(AverageAccumulator, MultipleValues) {
    AverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", 10});
    acc.Accumulate(metric::MetricResult{"test", 20});
    acc.Accumulate(metric::MetricResult{"test", 30});
    acc.Finalize();

    EXPECT_DOUBLE_EQ(acc.Get(), 20.0);
}

TEST(AverageAccumulator, ZeroValue) {
    AverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", 0});
    acc.Accumulate(metric::MetricResult{"test", 0});
    acc.Finalize();

    EXPECT_DOUBLE_EQ(acc.Get(), 0.0);
}

TEST(AverageAccumulator, NegativeValues) {
    AverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", -10});
    acc.Accumulate(metric::MetricResult{"test", -20});
    acc.Finalize();

    EXPECT_DOUBLE_EQ(acc.Get(), -15.0);
}

TEST(AverageAccumulator, MixedValues) {
    AverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", -10});
    acc.Accumulate(metric::MetricResult{"test", 10});
    acc.Accumulate(metric::MetricResult{"test", 5});
    acc.Finalize();

    EXPECT_DOUBLE_EQ(acc.Get(), 5.0 / 3.0);
}

TEST(AverageAccumulator, GetBeforeFinalizeThrows) {
    AverageAccumulator acc;
    acc.Accumulate(metric::MetricResult{"test", 10});

    EXPECT_THROW(acc.Get(), std::runtime_error);
}

TEST(AverageAccumulator, ResetWorks) {
    AverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", 10});
    acc.Accumulate(metric::MetricResult{"test", 20});
    acc.Finalize();
    EXPECT_DOUBLE_EQ(acc.Get(), 15.0);

    acc.Reset();
    acc.Accumulate(metric::MetricResult{"test", 30});
    acc.Finalize();
    EXPECT_DOUBLE_EQ(acc.Get(), 30.0);
}

TEST(AverageAccumulator, LargeValues) {
    AverageAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", 1000000});
    acc.Accumulate(metric::MetricResult{"test", 2000000});
    acc.Accumulate(metric::MetricResult{"test", 3000000});
    acc.Finalize();

    EXPECT_DOUBLE_EQ(acc.Get(), 2000000.0);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test

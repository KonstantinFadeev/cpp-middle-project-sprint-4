#include "metric_accumulator_impl/categorical_accumulator.hpp"

#include <gtest/gtest.h>

#include <stdexcept>
#include <string>

namespace analyzer::metric_accumulator::metric_accumulator_impl::test {

TEST(CategoricalAccumulator, SingleCategory) {
    CategoricalAccumulator acc;
    metric::MetricResult result{"test", std::string("Snake Case")};

    acc.Accumulate(result);
    acc.Finalize();

    auto categories = acc.Get();
    EXPECT_EQ(categories.size(), 1);
    EXPECT_EQ(categories.at("Snake Case"), 1);
}

TEST(CategoricalAccumulator, MultipleCategories) {
    CategoricalAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", std::string("Snake Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Camel Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Pascal Case")});
    acc.Finalize();

    auto categories = acc.Get();
    EXPECT_EQ(categories.size(), 3);
    EXPECT_EQ(categories.at("Snake Case"), 1);
    EXPECT_EQ(categories.at("Camel Case"), 1);
    EXPECT_EQ(categories.at("Pascal Case"), 1);
}

TEST(CategoricalAccumulator, RepeatedCategories) {
    CategoricalAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", std::string("Snake Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Snake Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Camel Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Snake Case")});
    acc.Finalize();

    auto categories = acc.Get();
    EXPECT_EQ(categories.size(), 2);
    EXPECT_EQ(categories.at("Snake Case"), 3);
    EXPECT_EQ(categories.at("Camel Case"), 1);
}

TEST(CategoricalAccumulator, UnknownCategory) {
    CategoricalAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", std::string("Unknown")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Unknown")});
    acc.Finalize();

    auto categories = acc.Get();
    EXPECT_EQ(categories.size(), 1);
    EXPECT_EQ(categories.at("Unknown"), 2);
}

TEST(CategoricalAccumulator, MixedCategories) {
    CategoricalAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", std::string("Snake Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Pascal Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Snake Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Lower Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Pascal Case")});
    acc.Finalize();

    auto categories = acc.Get();
    EXPECT_EQ(categories.size(), 3);
    EXPECT_EQ(categories.at("Snake Case"), 2);
    EXPECT_EQ(categories.at("Pascal Case"), 2);
    EXPECT_EQ(categories.at("Lower Case"), 1);
}

TEST(CategoricalAccumulator, GetBeforeFinalizeThrows) {
    CategoricalAccumulator acc;
    acc.Accumulate(metric::MetricResult{"test", std::string("Snake Case")});

    EXPECT_THROW(acc.Get(), std::runtime_error);
}

TEST(CategoricalAccumulator, ResetWorks) {
    CategoricalAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", std::string("Snake Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Camel Case")});
    acc.Finalize();

    auto categories1 = acc.Get();
    EXPECT_EQ(categories1.size(), 2);

    acc.Reset();
    acc.Accumulate(metric::MetricResult{"test", std::string("Pascal Case")});
    acc.Finalize();

    auto categories2 = acc.Get();
    EXPECT_EQ(categories2.size(), 1);
    EXPECT_EQ(categories2.at("Pascal Case"), 1);
}

TEST(CategoricalAccumulator, AllStandardCategories) {
    CategoricalAccumulator acc;

    acc.Accumulate(metric::MetricResult{"test", std::string("Snake Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Camel Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Pascal Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Lower Case")});
    acc.Accumulate(metric::MetricResult{"test", std::string("Unknown")});
    acc.Finalize();

    auto categories = acc.Get();
    EXPECT_EQ(categories.size(), 5);
    EXPECT_EQ(categories.at("Snake Case"), 1);
    EXPECT_EQ(categories.at("Camel Case"), 1);
    EXPECT_EQ(categories.at("Pascal Case"), 1);
    EXPECT_EQ(categories.at("Lower Case"), 1);
    EXPECT_EQ(categories.at("Unknown"), 1);
}

}  // namespace analyzer::metric_accumulator::metric_accumulator_impl::test

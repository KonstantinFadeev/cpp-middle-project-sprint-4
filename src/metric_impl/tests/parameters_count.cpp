#include "metric_impl/parameters_count.hpp"

#include <gtest/gtest.h>

#include "file.hpp"
#include "function.hpp"

namespace analyzer::metric::metric_impl {

TEST(CountParametersMetric, SimpleFunction) {
    file::File f("simple.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CountParametersMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 0);
}

TEST(CountParametersMetric, IfStatement) {
    file::File f("if.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CountParametersMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 1);
}

TEST(CountParametersMetric, Comments) {
    file::File f("comments.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CountParametersMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 3);
}

TEST(CountParametersMetric, ManyParameters) {
    file::File f("many_parameters.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CountParametersMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 5);
}

TEST(CountParametersMetric, NestedIf) {
    file::File f("nested_if.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CountParametersMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 2);
}

TEST(CountParametersMetric, Loops) {
    file::File f("loops.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CountParametersMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 1);
}

TEST(CountParametersMetric, Ternary) {
    file::File f("ternary.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CountParametersMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 1);
}

TEST(CountParametersMetric, Exceptions) {
    file::File f("exceptions.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CountParametersMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 0);
}

TEST(CountParametersMetric, MatchCase) {
    file::File f("match_case.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CountParametersMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 1);
}

TEST(CountParametersMetric, ManyLines) {
    file::File f("many_lines.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CountParametersMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 0);
}

}  // namespace analyzer::metric::metric_impl

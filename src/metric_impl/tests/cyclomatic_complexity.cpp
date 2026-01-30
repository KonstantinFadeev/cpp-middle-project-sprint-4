#include "metric_impl/cyclomatic_complexity.hpp"

#include <gtest/gtest.h>

#include "file.hpp"
#include "function.hpp"

namespace analyzer::metric::metric_impl {

TEST(CyclomaticComplexityMetric, SimpleFunction) {
    file::File f("simple.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CyclomaticComplexityMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 2);
}

TEST(CyclomaticComplexityMetric, IfStatement) {
    file::File f("if.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CyclomaticComplexityMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 2);
}

TEST(CyclomaticComplexityMetric, Comments) {
    file::File f("comments.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CyclomaticComplexityMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 1);
}

TEST(CyclomaticComplexityMetric, ManyParameters) {
    file::File f("many_parameters.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CyclomaticComplexityMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 2);
}

TEST(CyclomaticComplexityMetric, NestedIf) {
    file::File f("nested_if.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CyclomaticComplexityMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 4);
}

TEST(CyclomaticComplexityMetric, Loops) {
    file::File f("loops.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CyclomaticComplexityMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 4);
}

TEST(CyclomaticComplexityMetric, Ternary) {
    file::File f("ternary.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CyclomaticComplexityMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 3);
}

TEST(CyclomaticComplexityMetric, Exceptions) {
    file::File f("exceptions.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CyclomaticComplexityMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 4);
}

TEST(CyclomaticComplexityMetric, MatchCase) {
    file::File f("match_case.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CyclomaticComplexityMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 4);
}

TEST(CyclomaticComplexityMetric, ManyLines) {
    file::File f("many_lines.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CyclomaticComplexityMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 2);
}

}  // namespace analyzer::metric::metric_impl

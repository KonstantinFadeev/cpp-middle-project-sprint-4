#include "metric_impl/code_lines_count.hpp"

#include <gtest/gtest.h>

#include "file.hpp"
#include "function.hpp"

namespace analyzer::metric::metric_impl {

TEST(CodeLinesCountMetric, SimpleFunction) {
    file::File f("simple.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CodeLinesCountMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 5);
}

TEST(CodeLinesCountMetric, IfStatement) {
    file::File f("if.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CodeLinesCountMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 3);
}

TEST(CodeLinesCountMetric, Comments) {
    file::File f("comments.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CodeLinesCountMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 3);
}

TEST(CodeLinesCountMetric, ManyParameters) {
    file::File f("many_parameters.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CodeLinesCountMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 1);
}

TEST(CodeLinesCountMetric, NestedIf) {
    file::File f("nested_if.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CodeLinesCountMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 8);
}

TEST(CodeLinesCountMetric, Loops) {
    file::File f("loops.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CodeLinesCountMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 6);
}

TEST(CodeLinesCountMetric, Ternary) {
    file::File f("ternary.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CodeLinesCountMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 1);
}

TEST(CodeLinesCountMetric, Exceptions) {
    file::File f("exceptions.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CodeLinesCountMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 7);
}

TEST(CodeLinesCountMetric, MatchCase) {
    file::File f("match_case.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CodeLinesCountMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 7);
}

TEST(CodeLinesCountMetric, ManyLines) {
    file::File f("many_lines.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    CodeLinesCountMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<int>(result.value), 11);
}

}  // namespace analyzer::metric::metric_impl

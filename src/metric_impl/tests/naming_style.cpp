#include "metric_impl/naming_style.hpp"

#include <gtest/gtest.h>

#include "file.hpp"
#include "function.hpp"

namespace analyzer::metric::metric_impl {

TEST(NamingStyleMetric, SimpleFunction) {
    file::File f("simple.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    NamingStyleMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<std::string>(result.value), "Snake Case");
}

TEST(NamingStyleMetric, IfStatement) {
    file::File f("if.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    NamingStyleMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<std::string>(result.value), "Camel Case");
}

TEST(NamingStyleMetric, Comments) {
    file::File f("comments.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    NamingStyleMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<std::string>(result.value), "Unknown");
}

TEST(NamingStyleMetric, ManyParameters) {
    file::File f("many_parameters.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    NamingStyleMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<std::string>(result.value), "Snake Case");
}

TEST(NamingStyleMetric, NestedIf) {
    file::File f("nested_if.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    NamingStyleMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<std::string>(result.value), "Pascal Case");
}

TEST(NamingStyleMetric, Loops) {
    file::File f("loops.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    NamingStyleMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<std::string>(result.value), "Pascal Case");
}

TEST(NamingStyleMetric, Ternary) {
    file::File f("ternary.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    NamingStyleMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<std::string>(result.value), "Unknown");
}

TEST(NamingStyleMetric, Exceptions) {
    file::File f("exceptions.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    NamingStyleMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<std::string>(result.value), "Unknown");
}

TEST(NamingStyleMetric, MatchCase) {
    file::File f("match_case.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    NamingStyleMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<std::string>(result.value), "Unknown");
}

TEST(NamingStyleMetric, ManyLines) {
    file::File f("many_lines.py");
    function::FunctionExtractor extractor;
    auto functions = extractor.Get(f);

    NamingStyleMetric metric;
    auto result = metric.Calculate(functions[0]);

    EXPECT_EQ(std::get<std::string>(result.value), "Lower Case");
}

}  // namespace analyzer::metric::metric_impl

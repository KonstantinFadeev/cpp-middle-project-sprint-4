#include <unistd.h>

#include <algorithm>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iomanip>
#include <iostream>
#include <print>
#include <ranges>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

#include "file.hpp"
#include "function.hpp"
#include "metric.hpp"
#include "metric_accumulator.hpp"

namespace analyzer {

namespace rv = std::ranges::views;
namespace rs = std::ranges;
/**
 * @brief Анализирует список Python-файлов и извлекает метрики для всех функций и методов.
 *
 * Эта функция — центральный "конвейер" обработки:
 * 1. Принимает имена файлов.
 * 2. Для каждого файла создаёт объект `File`, который автоматически парсит его через tree-sitter
 *    и строит AST.
 * 3. Извлекает из AST все функции и методы с помощью `FunctionExtractor`.
 * 4. Объединяет все функции из всех файлов в один плоский список (`join`).
 * 5. Для каждой функции вычисляет набор метрик через переданный `metric_extractor`.
 * 6. Возвращает вектор пар: (функция, результаты её метрик).
 */
auto AnalyseFunctions(const std::vector<std::string> &files,
                      const analyzer::metric::MetricExtractor &metric_extractor) {
    using AnalysisResult = std::vector<std::pair<function::Function, metric::MetricResults>>;

    auto create_file = [](const std::string &filename) { return file::File(filename); };

    auto extract_functions = [](const file::File &f) {
        function::FunctionExtractor extractor;
        return extractor.Get(f);
    };

    auto compute_metrics = [&metric_extractor](const function::Function &func) {
        return std::make_pair(func, metric_extractor.Get(func));
    };

    auto files_view = files | rv::transform(create_file);
    auto functions_view = files_view | rv::transform(extract_functions) | rv::join;
    auto results_view = functions_view | rv::transform(compute_metrics);

    AnalysisResult result;
    rs::for_each(results_view, [&result](auto &&elem) { result.push_back(std::forward<decltype(elem)>(elem)); });

    return result;
}

/**
 *
 * @brief Группирует результаты анализа по классам.
 *
 * Эта функция:
 * 1. Отфильтровывает только те функции, которые являются **методами классов**
 *    (у них `class_name.has_value()` == true).
 * 2. Группирует последовательные элементы с одинаковым именем класса с помощью `chunk_by`.
 *
 * Важно:
 * - `chunk_by` работает только с **последовательными** одинаковыми элементами!
 *   Поэтому предполагается, что входной диапазон уже упорядочен по классам
 *   (например, порядок методов в AST сохраняется как в исходном файле).
 * - Если порядок нарушен, один и тот же класс может быть разбит на несколько групп.
 *
 *  Чтобы убедиться, что фильтрация работает, проверьте, что свободные функции (без class_name)
 * действительно исчезают из результата.
 */
auto SplitByClasses(const auto &analysis) {
    using AnalysisResult = std::remove_cvref_t<decltype(analysis)>;

    auto is_method = [](const auto &elem) { return elem.first.class_name.has_value(); };

    auto same_class = [](const auto &a, const auto &b) { return a.first.class_name == b.first.class_name; };

    auto methods_view = analysis | rv::filter(is_method);
    auto grouped_view = methods_view | rv::chunk_by(same_class);

    auto to_vector = [](auto &&chunk) {
        AnalysisResult result;
        rs::for_each(chunk, [&result](auto &&elem) { result.push_back(std::forward<decltype(elem)>(elem)); });
        return result;
    };

    auto result_view = grouped_view | rv::transform(to_vector);

    std::vector<AnalysisResult> final_result;
    rs::for_each(result_view,
                 [&final_result](auto &&elem) { final_result.push_back(std::forward<decltype(elem)>(elem)); });

    return final_result;
}

/**
 * @brief Группирует результаты анализа по исходным файлам.
 *
 * Эта функция:
 * - Разбивает весь список функций на группы, где каждая группа содержит
 *   только функции из одного и того же файла (`filename`).
 * - Использует `chunk_by`, поэтому **порядок функций в `analysis` должен быть по файлам**.
 */
auto SplitByFiles(const auto &analysis) {
    using AnalysisResult = std::remove_cvref_t<decltype(analysis)>;

    auto same_file = [](const auto &a, const auto &b) { return a.first.filename == b.first.filename; };

    auto grouped_view = analysis | rv::chunk_by(same_file);

    auto to_vector = [](auto &&chunk) {
        AnalysisResult result;
        rs::for_each(chunk, [&result](auto &&elem) { result.push_back(std::forward<decltype(elem)>(elem)); });
        return result;
    };

    auto result_view = grouped_view | rv::transform(to_vector);

    std::vector<AnalysisResult> final_result;
    rs::for_each(result_view,
                 [&final_result](auto &&elem) { final_result.push_back(std::forward<decltype(elem)>(elem)); });

    return final_result;
}

/**
 * @brief Агрегирует метрики всех функций с помощью аккумулятора.
 *
 * Эта функция:
 * - Проходит по каждому элементу результата `AnalyseFunctions`
 *   (то есть по каждой функции и её метрикам).
 * - Передаёт результаты метрик (`elem.second`) в аккумулятор через `AccumulateNextFunctionResults`.
 */
void AccumulateFunctionAnalysis(const auto &analysis, analyzer::metric_accumulator::MetricsAccumulator &accumulator) {
    auto accumulate_metrics = [&accumulator](const auto &elem) {
        accumulator.AccumulateNextFunctionResults(elem.second);
    };

    rs::for_each(analysis, accumulate_metrics);
}

}  // namespace analyzer

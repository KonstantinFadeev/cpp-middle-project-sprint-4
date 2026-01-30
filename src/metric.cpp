#include "metric.hpp"

#include <unistd.h>

#include <algorithm>
#include <any>
#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <ranges>
#include <sstream>
#include <string>
#include <variant>
#include <vector>

#include "function.hpp"

namespace analyzer::metric {
void MetricExtractor::RegisterMetric(std::unique_ptr<IMetric> metric) { metrics.push_back(std::move(metric)); }

MetricResults MetricExtractor::Get(const function::Function &func) const {
    namespace rv = std::ranges::views;
    namespace rs = std::ranges;

    auto calculate_metric = [&func](const std::unique_ptr<IMetric> &metric) { return metric->Calculate(func); };

    auto results = metrics | rv::transform(calculate_metric);

    return MetricResults{rs::begin(results), rs::end(results)};
}

}  // namespace analyzer::metric

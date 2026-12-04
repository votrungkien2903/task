#include "RandomGenerator.h"
#include <stdexcept>

namespace {
int CheckedMin(const int minValue, const int maxValue) {
    if (minValue > maxValue) throw std::invalid_argument("Нижняя граница больше верхней");
    return minValue;
}
}

RandomGenerator::RandomGenerator(const int minValue, const int maxValue)
    : engine_(std::random_device{}()), distribution_(CheckedMin(minValue, maxValue), maxValue) {}

void RandomGenerator::Fill(Matrix& matrix) const {
    for (std::size_t r = 0; r < matrix.GetRows(); ++r)
        for (std::size_t c = 0; c < matrix.GetCols(); ++c) matrix.Set(r, c, distribution_(engine_));
}

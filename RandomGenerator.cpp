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

bool RandomGenerator::IsAssigned(std::size_t, std::size_t) const {
    return distribution_(engine_) != 0;
}

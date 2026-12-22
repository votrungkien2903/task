#pragma once
#include <random>

#include "Generator.h"

/// Генератор случайного решения о связи в заданном целочисленном диапазоне.
class RandomGenerator : public Generator {
public:
    RandomGenerator(const int minValue, const int maxValue);
    bool IsAssigned(std::size_t workerIndex, std::size_t patientIndex) const override;

private:
    mutable std::mt19937 engine_;
    mutable std::uniform_int_distribution<int> distribution_;
};

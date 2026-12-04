#pragma once
#include <random>

#include "Generator.h"

/// Генератор случайного заполнения: целые числа из отрезка [minValue, maxValue].
class RandomGenerator : public Generator {
public:
    /// Конструктор: границы диапазона. Бросает std::invalid_argument, если minValue > maxValue.
    RandomGenerator(const int minValue, const int maxValue);

    /// Заполняет матрицу случайными числами.
    void Fill(Matrix& matrix) const override;

private:
    mutable std::mt19937 engine_;
    mutable std::uniform_int_distribution<int> distribution_;
};

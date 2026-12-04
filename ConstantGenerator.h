#pragma once
#include "Generator.h"

/// Генератор-константа: заполняет все элементы матрицы одним значением.
class ConstantGenerator : public Generator {
public:
    /// Конструктор: значение, которым будут заполнены элементы.
    explicit ConstantGenerator(const int value);

    /// Заполняет матрицу константой.
    void Fill(Matrix& matrix) const override;

private:
    int value_;
};

#pragma once
#include <cstddef>
#include <functional>

#include "Generator.h"

/// Генератор, получающий решение о каждой связи от функции-поставщика.
class KeyboardGenerator : public Generator {
public:
    using ValueSupplier = std::function<int(std::size_t workerIndex, std::size_t patientIndex)>;

    explicit KeyboardGenerator(ValueSupplier supplier);
    bool IsAssigned(std::size_t workerIndex, std::size_t patientIndex) const override;

private:
    ValueSupplier supplier_;
};

#include "KeyboardGenerator.h"
#include <stdexcept>
#include <utility>

KeyboardGenerator::KeyboardGenerator(ValueSupplier supplier) : supplier_(std::move(supplier)) {
    if (!supplier_) throw std::invalid_argument("Поставщик значений не задан");
}

bool KeyboardGenerator::IsAssigned(const std::size_t workerIndex, const std::size_t patientIndex) const {
    return supplier_(workerIndex, patientIndex) != 0;
}

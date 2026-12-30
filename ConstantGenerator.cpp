#include "ConstantGenerator.h"

ConstantGenerator::ConstantGenerator(const int value) : value_(value) {}

bool ConstantGenerator::IsAssigned(std::size_t, std::size_t) const {
    return value_ != 0;
}

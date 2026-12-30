#pragma once
#include "Generator.h"

/// Генератор, который создаёт или не создаёт все связи одним значением.
class ConstantGenerator : public Generator {
public:
    explicit ConstantGenerator(const int value);
    bool IsAssigned(std::size_t workerIndex, std::size_t patientIndex) const override;

private:
    int value_;
};

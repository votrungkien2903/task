#pragma once
#include <cstddef>

/// Абстрактная стратегия определения связи между работником и пациентом.
class Generator {
public:
    virtual ~Generator();

    /// Возвращает true, если работник с индексом workerIndex наблюдает пациента patientIndex.
    virtual bool IsAssigned(std::size_t workerIndex, std::size_t patientIndex) const = 0;
};

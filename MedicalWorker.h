#pragma once
#include <string>
#include <vector>

#include "Person.h"

class Patient;

/// Абстрактный медицинский работник: общий предок врача и медсестры.
class MedicalWorker : public Person {
public:
    MedicalWorker(const int id, const std::string name);

    /// Добавляет пациента в список наблюдаемых.
    void AddPatient(Patient& patient);
    /// Удаляет пациента из списка наблюдаемых.
    void RemovePatient(const Patient& patient);
    /// Удаляет все связи с пациентами.
    void ClearPatients();
    /// Возвращает список наблюдаемых пациентов.
    std::vector<const Patient*> GetPatients() const;

private:
    std::vector<Patient*> patients_;
};

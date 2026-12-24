#pragma once
#include <functional>
#include <string>
#include <vector>

#include "Person.h"

class Patient;

/// Абстрактный медицинский работник: общий предок врача и медсестры.
class MedicalWorker : public Person {
public:
    MedicalWorker(const int id, const std::string name);

    void AddPatient(Patient& patient);
    void RemovePatient(const Patient& patient);
    void ClearPatients();
    std::vector<std::reference_wrapper<const Patient>> GetPatients() const;

private:
    std::vector<std::reference_wrapper<Patient>> patients_;
};

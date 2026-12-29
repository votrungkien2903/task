#include "Ward.h"
#include <algorithm>
#include "Patient.h"

Ward::Ward(const int number, const int capacity) : number_(number), capacity_(capacity) {}
int Ward::GetNumber() const { return number_; }
int Ward::GetCapacity() const { return capacity_; }

void Ward::AddPatient(Patient& patient) {
    const auto found = std::find(patients_.begin(), patients_.end(), &patient);
    if (found == patients_.end()) patients_.push_back(&patient);
}

void Ward::RemovePatient(const Patient& patient) {
    patients_.erase(std::remove(patients_.begin(), patients_.end(), &patient), patients_.end());
}

std::vector<const Patient*> Ward::GetPatients() const {
    std::vector<const Patient*> result;
    result.reserve(patients_.size());
    for (const auto* patient : patients_) result.push_back(patient);
    return result;
}

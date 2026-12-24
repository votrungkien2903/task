#include "Ward.h"
#include <algorithm>

#include "Patient.h"

Ward::Ward(const int number, const int capacity) : number_(number), capacity_(capacity) {}

int Ward::GetNumber() const { return number_; }

int Ward::GetCapacity() const { return capacity_; }

void Ward::AddPatient(Patient& patient) {
    const auto found = std::find_if(patients_.begin(), patients_.end(),
        [&patient](const auto& current) { return &current.get() == &patient; });
    if (found == patients_.end()) patients_.push_back(std::ref(patient));
}

void Ward::RemovePatient(const Patient& patient) {
    patients_.erase(std::remove_if(patients_.begin(), patients_.end(),
        [&patient](const auto& current) { return &current.get() == &patient; }), patients_.end());
}

std::vector<std::reference_wrapper<const Patient>> Ward::GetPatients() const {
    std::vector<std::reference_wrapper<const Patient>> result;
    result.reserve(patients_.size());
    for (const auto& patient : patients_) result.emplace_back(patient.get());
    return result;
}

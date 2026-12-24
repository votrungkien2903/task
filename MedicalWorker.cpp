#include "MedicalWorker.h"
#include <algorithm>

#include "Patient.h"

MedicalWorker::MedicalWorker(const int id, const std::string name) : Person(id, name) {}

void MedicalWorker::AddPatient(Patient& patient) {
    const auto found = std::find_if(patients_.begin(), patients_.end(),
        [&patient](const auto& current) { return &current.get() == &patient; });
    if (found == patients_.end()) patients_.push_back(std::ref(patient));
}

void MedicalWorker::RemovePatient(const Patient& patient) {
    patients_.erase(std::remove_if(patients_.begin(), patients_.end(),
        [&patient](const auto& current) { return &current.get() == &patient; }), patients_.end());
}

void MedicalWorker::ClearPatients() {
    patients_.clear();
}

std::vector<std::reference_wrapper<const Patient>> MedicalWorker::GetPatients() const {
    std::vector<std::reference_wrapper<const Patient>> result;
    result.reserve(patients_.size());
    for (const auto& patient : patients_) result.emplace_back(patient.get());
    return result;
}

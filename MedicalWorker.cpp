#include "MedicalWorker.h"
#include <algorithm>

#include "Patient.h"

MedicalWorker::MedicalWorker(const int id, const std::string name) : Person(id, name) {}

void MedicalWorker::AddPatient(Patient& patient) {
    if (std::find(patients_.begin(), patients_.end(), &patient) == patients_.end())
        patients_.push_back(&patient);
}

void MedicalWorker::RemovePatient(const Patient& patient) {
    patients_.erase(std::remove(patients_.begin(), patients_.end(), &patient), patients_.end());
}

void MedicalWorker::ClearPatients() {
    patients_.clear();
}

std::vector<const Patient*> MedicalWorker::GetPatients() const {
    return std::vector<const Patient*>(patients_.begin(), patients_.end());
}

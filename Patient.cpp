#include "Patient.h"
#include <algorithm>

#include "MedicalWorker.h"

Patient::Patient(const int id, const std::string name, const std::string diagnosis)
    : Person(id, name), diagnosis_(diagnosis), wardNumber_(NoWard) {}

int Patient::GetWardNumber() const { return wardNumber_; }

void Patient::SetWardNumber(const int wardNumber) { wardNumber_ = wardNumber; }

void Patient::AddWorker(MedicalWorker& worker) {
    if (std::find(workers_.begin(), workers_.end(), &worker) == workers_.end())
        workers_.push_back(&worker);
}

void Patient::RemoveWorker(const MedicalWorker& worker) {
    workers_.erase(std::remove(workers_.begin(), workers_.end(), &worker), workers_.end());
}

void Patient::ClearWorkers() {
    workers_.clear();
}

std::vector<const MedicalWorker*> Patient::GetWorkers() const {
    return std::vector<const MedicalWorker*>(workers_.begin(), workers_.end());
}

std::string Patient::GetInfo() const {
    const std::string ward = (wardNumber_ == NoWard) ? "не размещён" : "палата " + std::to_string(wardNumber_);
    return "Пациент [id=" + std::to_string(GetId()) + "] " + GetName() +
           ", диагноз: " + diagnosis_ + ", " + ward;
}

#include "Patient.h"
#include <algorithm>

#include "MedicalWorker.h"

Patient::Patient(const int id, const std::string name, const std::string diagnosis)
    : Person(id, name), diagnosis_(diagnosis), wardNumber_(NoWard) {}

int Patient::GetWardNumber() const { return wardNumber_; }

void Patient::SetWardNumber(const int wardNumber) { wardNumber_ = wardNumber; }

void Patient::AddWorker(MedicalWorker& worker) {
    const auto found = std::find_if(workers_.begin(), workers_.end(),
        [&worker](const auto& current) { return &current.get() == &worker; });
    if (found == workers_.end()) workers_.push_back(std::ref(worker));
}

void Patient::RemoveWorker(const MedicalWorker& worker) {
    workers_.erase(std::remove_if(workers_.begin(), workers_.end(),
        [&worker](const auto& current) { return &current.get() == &worker; }), workers_.end());
}

void Patient::ClearWorkers() {
    workers_.clear();
}

std::vector<std::reference_wrapper<const MedicalWorker>> Patient::GetWorkers() const {
    std::vector<std::reference_wrapper<const MedicalWorker>> result;
    result.reserve(workers_.size());
    for (const auto& worker : workers_) result.emplace_back(worker.get());
    return result;
}

std::string Patient::GetInfo() const {
    const std::string ward = (wardNumber_ == NoWard) ? "не размещён" : "палата " + std::to_string(wardNumber_);
    return "Пациент [id=" + std::to_string(GetId()) + "] " + GetName() +
           ", диагноз: " + diagnosis_ + ", " + ward;
}

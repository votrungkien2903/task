#include "Exercise.h"
#include <stdexcept>
#include <utility>

namespace {
template <typename T>
std::vector<std::string> ToLines(const std::vector<const T*>& items) {
    std::vector<std::string> lines;
    for (const T* item : items) lines.push_back(item->GetInfo());
    return lines;
}
}

Exercise::Exercise(Hospital& hospital, std::shared_ptr<Generator> generator)
    : hospital_(hospital), generator_(std::move(generator)) {
    if (!generator_) throw std::invalid_argument("Генератор не задан");
}

void Exercise::Execute() { hospital_.FillLinks(*generator_); }

std::vector<std::string> Exercise::WorkersInfo() const { return ToLines(hospital_.GetWorkers()); }

std::vector<std::string> Exercise::WorkersOfPatientInfo(int patientId) const {
    return ToLines(hospital_.GetWorkersOfPatient(patientId));
}

std::vector<std::string> Exercise::PatientsInfo() const { return ToLines(hospital_.GetPatients()); }

std::vector<std::string> Exercise::PatientsOfWorkerInfo(int workerId) const {
    return ToLines(hospital_.GetPatientsOfWorker(workerId));
}

std::vector<std::string> Exercise::WardsInfo() const {
    std::vector<std::string> lines;
    for (const auto& [number, patients] : hospital_.GetPatientsByWard()) {
        if (patients.empty()) {
            lines.push_back("Палата " + std::to_string(number) + ": свободна");
            continue;
        }
        lines.push_back("Палата " + std::to_string(number) + ":");
        for (const Patient* patient : patients) lines.push_back("  " + patient->GetInfo());
    }
    return lines;
}

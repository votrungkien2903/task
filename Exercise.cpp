#include "Exercise.h"

namespace {
template <typename T>
std::vector<std::string> ToLines(
    const std::vector<std::reference_wrapper<const T>>& items) {
    std::vector<std::string> lines;
    lines.reserve(items.size());
    for (const auto& item : items) lines.push_back(item.get().GetInfo());
    return lines;
}
}

Exercise::Exercise(Hospital& hospital, const Generator& generator)
    : hospital_(hospital), generator_(generator) {}

void Exercise::Execute() { hospital_.FillLinks(generator_); }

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
        for (const auto& patient : patients) lines.push_back("  " + patient.get().GetInfo());
    }
    return lines;
}

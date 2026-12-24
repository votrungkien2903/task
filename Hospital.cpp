#include "Hospital.h"
#include <algorithm>
#include <stdexcept>

void Hospital::AddWorker(MedicalWorker& worker) {
    const auto found = std::find_if(workers_.begin(), workers_.end(),
        [&worker](const auto& current) { return &current.get() == &worker; });
    if (found != workers_.end())
        throw std::invalid_argument("Работник с таким id уже существует");
    for (const auto& current : workers_)
        if (current.get().GetId() == worker.GetId())
            throw std::invalid_argument("Работник с таким id уже существует");
    workers_.push_back(std::ref(worker));
}

void Hospital::AddPatient(Patient& patient) {
    for (const auto& current : patients_)
        if (current.get().GetId() == patient.GetId())
            throw std::invalid_argument("Пациент с таким id уже существует");
    patients_.push_back(std::ref(patient));
}

void Hospital::AddWard(const Ward& ward) {
    if (ward.GetCapacity() <= 0)
        throw std::invalid_argument("Вместимость палаты должна быть положительной");
    for (const auto& current : wards_)
        if (current.GetNumber() == ward.GetNumber())
            throw std::invalid_argument("Палата с таким номером уже существует");
    wards_.push_back(ward);
}

void Hospital::PlacePatientInWard(const int patientId, const int wardNumber) {
    Patient& patient = patients_[FindPatientIndex(patientId)].get();
    Ward& targetWard = FindWard(wardNumber);

    if (patient.GetWardNumber() == wardNumber) return;

    if (targetWard.GetPatients().size() >= static_cast<std::size_t>(targetWard.GetCapacity()))
        throw std::runtime_error("В палате нет свободных мест");

    if (patient.GetWardNumber() != Patient::NoWard)
        FindWard(patient.GetWardNumber()).RemovePatient(patient);

    targetWard.AddPatient(patient);
    patient.SetWardNumber(wardNumber);
}

void Hospital::FillLinks(const Generator& generator) {
    if (workers_.empty() || patients_.empty())
        throw std::logic_error("Для создания связей нужен хотя бы один работник и один пациент");

    for (auto& worker : workers_)
        worker.get().ClearPatients();
    for (auto& patient : patients_)
        patient.get().ClearWorkers();

    for (std::size_t workerIndex = 0; workerIndex < workers_.size(); ++workerIndex) {
        MedicalWorker& worker = workers_[workerIndex].get();
        for (std::size_t patientIndex = 0; patientIndex < patients_.size(); ++patientIndex) {
            Patient& patient = patients_[patientIndex].get();
            if (generator.IsAssigned(workerIndex, patientIndex)) {
                worker.AddPatient(patient);
                patient.AddWorker(worker);
            }
        }
    }
}

std::vector<std::reference_wrapper<const MedicalWorker>> Hospital::GetWorkers() const {
    std::vector<std::reference_wrapper<const MedicalWorker>> result;
    result.reserve(workers_.size());
    for (const auto& worker : workers_) result.emplace_back(worker.get());
    return result;
}

std::vector<std::reference_wrapper<const MedicalWorker>> Hospital::GetWorkersOfPatient(const int patientId) const {
    return patients_[FindPatientIndex(patientId)].get().GetWorkers();
}

std::vector<std::reference_wrapper<const Patient>> Hospital::GetPatients() const {
    std::vector<std::reference_wrapper<const Patient>> result;
    result.reserve(patients_.size());
    for (const auto& patient : patients_) result.emplace_back(patient.get());
    return result;
}

std::vector<std::reference_wrapper<const Patient>> Hospital::GetPatientsOfWorker(const int workerId) const {
    return workers_[FindWorkerIndex(workerId)].get().GetPatients();
}

std::map<int, std::vector<std::reference_wrapper<const Patient>>> Hospital::GetPatientsByWard() const {
    std::map<int, std::vector<std::reference_wrapper<const Patient>>> result;
    for (const auto& ward : wards_)
        result[ward.GetNumber()] = ward.GetPatients();
    return result;
}

std::size_t Hospital::FindWorkerIndex(const int id) const {
    for (std::size_t i = 0; i < workers_.size(); ++i)
        if (workers_[i].get().GetId() == id) return i;
    throw std::invalid_argument("Медицинский работник не найден");
}

std::size_t Hospital::FindPatientIndex(const int id) const {
    for (std::size_t i = 0; i < patients_.size(); ++i)
        if (patients_[i].get().GetId() == id) return i;
    throw std::invalid_argument("Пациент не найден");
}

Ward& Hospital::FindWard(const int number) {
    for (auto& ward : wards_)
        if (ward.GetNumber() == number) return ward;
    throw std::invalid_argument("Палата не найдена");
}

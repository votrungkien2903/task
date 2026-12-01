#include "Hospital.h"
#include <stdexcept>
#include <utility>

void Hospital::AddWorker(MedicalWorker& worker) {
    for (const auto* current : workers_)
        if (current->GetId() == worker.GetId())
            throw std::invalid_argument("Работник с таким id уже существует");
    workers_.push_back(&worker);
    links_.reset();
}

void Hospital::AddPatient(Patient& patient) {
    for (const auto* current : patients_)
        if (current->GetId() == patient.GetId())
            throw std::invalid_argument("Пациент с таким id уже существует");
    patients_.push_back(&patient);
    links_.reset();
}

void Hospital::AddWard(const Ward& ward) {
    if (ward.GetCapacity() <= 0) throw std::invalid_argument("Вместимость палаты должна быть положительной");
    for (const auto& current : wards_)
        if (current.GetNumber() == ward.GetNumber())
            throw std::invalid_argument("Палата с таким номером уже существует");
    wards_.push_back(ward);
}

void Hospital::PlacePatientInWard(const int patientId, const int wardNumber) {
    Patient& patient = *patients_[FindPatientIndex(patientId)];
    const Ward& ward = FindWard(wardNumber);

    int occupied = 0;
    for (const auto* current : patients_)
        if (current->GetWardNumber() == wardNumber && current->GetId() != patientId) ++occupied;
    if (occupied >= ward.GetCapacity()) throw std::runtime_error("В палате нет свободных мест");

    patient.SetWardNumber(wardNumber);
}

void Hospital::FillLinks(const Generator& generator) {
    if (workers_.empty() || patients_.empty())
        throw std::logic_error("Для матрицы связей нужен хотя бы один работник и один пациент");
    Matrix matrix(workers_.size(), patients_.size());
    generator.Fill(matrix);
    links_ = std::move(matrix);
}

const Matrix& Hospital::GetLinks() const {
    if (!links_) throw std::logic_error("Матрица связей не заполнена: вызовите FillLinks()");
    return *links_;
}

std::vector<const MedicalWorker*> Hospital::GetWorkers() const {
    return std::vector<const MedicalWorker*>(workers_.begin(), workers_.end());
}

std::vector<const MedicalWorker*> Hospital::GetWorkersOfPatient(const int patientId) const {
    const std::size_t column = FindPatientIndex(patientId);
    const Matrix& links = GetLinks();
    std::vector<const MedicalWorker*> result;
    for (std::size_t r = 0; r < workers_.size(); ++r)
        if (links.Get(r, column) != 0) result.push_back(workers_[r]);
    return result;
}

std::vector<const Patient*> Hospital::GetPatients() const {
    return std::vector<const Patient*>(patients_.begin(), patients_.end());
}

std::vector<const Patient*> Hospital::GetPatientsOfWorker(const int workerId) const {
    const std::size_t row = FindWorkerIndex(workerId);
    const Matrix& links = GetLinks();
    std::vector<const Patient*> result;
    for (std::size_t c = 0; c < patients_.size(); ++c)
        if (links.Get(row, c) != 0) result.push_back(patients_[c]);
    return result;
}

std::map<int, std::vector<const Patient*>> Hospital::GetPatientsByWard() const {
    std::map<int, std::vector<const Patient*>> result;
    for (const auto& ward : wards_) result[ward.GetNumber()];
    for (const auto* patient : patients_)
        if (patient->GetWardNumber() != Patient::NoWard)
            result[patient->GetWardNumber()].push_back(patient);
    return result;
}

std::size_t Hospital::FindWorkerIndex(const int id) const {
    for (std::size_t i = 0; i < workers_.size(); ++i)
        if (workers_[i]->GetId() == id) return i;
    throw std::invalid_argument("Медицинский работник не найден");
}

std::size_t Hospital::FindPatientIndex(const int id) const {
    for (std::size_t i = 0; i < patients_.size(); ++i)
        if (patients_[i]->GetId() == id) return i;
    throw std::invalid_argument("Пациент не найден");
}

const Ward& Hospital::FindWard(const int number) const {
    for (const auto& ward : wards_)
        if (ward.GetNumber() == number) return ward;
    throw std::invalid_argument("Палата не найдена");
}

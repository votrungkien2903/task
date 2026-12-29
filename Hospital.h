#pragma once
#include <functional>
#include <map>
#include <vector>

#include "Generator.h"
#include "MedicalWorker.h"
#include "Patient.h"
#include "Ward.h"

/// Больница управляет работниками, пациентами, палатами и связями между ними.
/// Больница хранит ссылки на работников и пациентов, но не владеет ими.
/// Эти объекты должны существовать дольше Hospital.
class Hospital {
public:
    void AddWorker(MedicalWorker& worker);
    void AddPatient(Patient& patient);
    void AddWard(const Ward& ward);

    void PlacePatientInWard(const int patientId, const int wardNumber);
    void FillLinks(const Generator& generator);

    const std::vector<std::reference_wrapper<const MedicalWorker>>& GetWorkers() const;
    std::vector<std::reference_wrapper<const MedicalWorker>> GetWorkersOfPatient(const int patientId) const;
    std::vector<std::reference_wrapper<const Patient>> GetPatients() const;
    std::vector<std::reference_wrapper<const Patient>> GetPatientsOfWorker(const int workerId) const;
    std::map<int, std::vector<std::reference_wrapper<const Patient>>> GetPatientsByWard() const;

private:
    std::size_t FindWorkerIndex(const int id) const;
    std::size_t FindPatientIndex(const int id) const;
    Ward& FindWard(const int number);

    std::vector<std::reference_wrapper<MedicalWorker>> workers_;
    std::vector<std::reference_wrapper<const MedicalWorker>> workersView_;
    std::vector<std::reference_wrapper<Patient>> patients_;
    std::vector<Ward> wards_;
};

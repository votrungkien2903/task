#pragma once
#include <map>
#include <vector>

#include "Generator.h"
#include "MedicalWorker.h"
#include "Patient.h"
#include "Ward.h"

/// Больница управляет работниками, пациентами, палатами и связями между ними.
/// Связи хранятся непосредственно в vector внутри MedicalWorker и Patient.
/// Объекты работников и пациентов должны существовать дольше Hospital.
class Hospital {
public:
    void AddWorker(MedicalWorker& worker);
    void AddPatient(Patient& patient);
    void AddWard(const Ward& ward);

    /// Размещает пациента в палате или переселяет его в другую палату.
    void PlacePatientInWard(const int patientId, const int wardNumber);

    /// Создаёт связи «медицинский работник - пациент» с помощью генератора.
    void FillLinks(const Generator& generator);

    std::vector<const MedicalWorker*> GetWorkers() const;
    std::vector<const MedicalWorker*> GetWorkersOfPatient(const int patientId) const;
    std::vector<const Patient*> GetPatients() const;
    std::vector<const Patient*> GetPatientsOfWorker(const int workerId) const;
    std::map<int, std::vector<const Patient*>> GetPatientsByWard() const;

private:
    std::size_t FindWorkerIndex(const int id) const;
    std::size_t FindPatientIndex(const int id) const;
    Ward& FindWard(const int number);

    std::vector<const MedicalWorker*> workers_;
    std::vector<Patient*> patients_;
    std::vector<Ward> wards_;
};

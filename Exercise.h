#pragma once
#include <string>
#include <vector>

#include "Generator.h"
#include "Hospital.h"

/// Упражнение «Больница»: создаёт связи и выдаёт пять справок.
class Exercise {
public:
    Exercise(Hospital& hospital, const Generator& generator);
    void Execute();

    std::vector<std::string> WorkersInfo() const;
    std::vector<std::string> WorkersOfPatientInfo(int patientId) const;
    std::vector<std::string> PatientsInfo() const;
    std::vector<std::string> PatientsOfWorkerInfo(int workerId) const;
    std::vector<std::string> WardsInfo() const;

private:
    Hospital& hospital_;
    const Generator& generator_;
};

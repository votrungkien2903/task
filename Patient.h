#pragma once
#include <functional>
#include <string>
#include <vector>

#include "Person.h"

class MedicalWorker;

/// Пациент больницы: хранит ссылки на медицинских работников и номер палаты.
class Patient : public Person {
public:
    static constexpr int NoWard = -1;

    Patient(const int id, const std::string name, const std::string diagnosis);

    int GetWardNumber() const;
    void SetWardNumber(const int wardNumber);

    void AddWorker(MedicalWorker& worker);
    void RemoveWorker(const MedicalWorker& worker);
    void ClearWorkers();
    std::vector<std::reference_wrapper<const MedicalWorker>> GetWorkers() const;

    std::string GetInfo() const override;

private:
    std::string diagnosis_;
    int wardNumber_;
    std::vector<std::reference_wrapper<MedicalWorker>> workers_;
};

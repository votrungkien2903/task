#pragma once
#include <string>
#include <vector>

#include "Person.h"

class MedicalWorker;

/// Пациент больницы: хранит список медицинских работников и номер палаты.
class Patient : public Person {
public:
    static constexpr int NoWard = -1;

    Patient(const int id, const std::string name, const std::string diagnosis);

    int GetWardNumber() const;
    void SetWardNumber(const int wardNumber);

    /// Добавляет медицинского работника, наблюдающего пациента.
    void AddWorker(MedicalWorker& worker);
    /// Удаляет медицинского работника из списка наблюдающих.
    void RemoveWorker(const MedicalWorker& worker);
    /// Удаляет все связи с медицинскими работниками.
    void ClearWorkers();
    /// Возвращает список медицинских работников, наблюдающих пациента.
    std::vector<const MedicalWorker*> GetWorkers() const;

    std::string GetInfo() const override;

private:
    std::string diagnosis_;
    int wardNumber_;
    std::vector<MedicalWorker*> workers_;
};

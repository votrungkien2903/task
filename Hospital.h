#pragma once
#include <map>
#include <optional>
#include <vector>

#include "Generator.h"
#include "Matrix.h"
#include "MedicalWorker.h"
#include "Patient.h"
#include "Ward.h"

/// Больница хранит невладеющие указатели на работников и пациентов,
/// палаты и матрицу связей «работник - пациент».
/// Объекты работников и пациентов должны существовать дольше Hospital.
/// Матрица: строка = работник, столбец = пациент (в порядке добавления),
/// ненулевой элемент = «работник наблюдает пациента».
class Hospital {
public:
    /// Добавляет работника по константной ссылке. Объект должен существовать дольше Hospital.
    /// Бросает std::invalid_argument при повторе id.
    void AddWorker(const MedicalWorker& worker);

    /// Добавляет пациента по ссылке, поскольку Hospital изменяет его номер палаты.
    /// Объект должен существовать дольше Hospital. Бросает std::invalid_argument при повторе id.
    void AddPatient(Patient& patient);

    /// Добавляет палату. Бросает std::invalid_argument при повторе номера или вместимости <= 0.
    void AddWard(const Ward& ward);

    /// Размещает пациента в палате (при повторном вызове - переселяет).
    /// Бросает std::invalid_argument, если пациент или палата не найдены,
    /// и std::runtime_error, если в палате нет свободных мест.
    void PlacePatientInWard(const int patientId, const int wardNumber);

    /// Создаёт матрицу связей и заполняет её генератором (прежние связи заменяются).
    /// Бросает std::logic_error, если нет работников или пациентов.
    void FillLinks(const Generator& generator);

    /// Возвращает матрицу связей. Бросает std::logic_error, если связи не заполнены.
    const Matrix& GetLinks() const;

    /// Возвращает невладеющие указатели на всех медицинских работников.
    std::vector<const MedicalWorker*> GetWorkers() const;

    /// Возвращает работников, наблюдающих за пациентом patientId.
    /// Бросает std::invalid_argument, если пациента нет, и std::logic_error, если связи не заполнены.
    std::vector<const MedicalWorker*> GetWorkersOfPatient(const int patientId) const;

    /// Возвращает невладеющие указатели на всех пациентов.
    std::vector<const Patient*> GetPatients() const;

    /// Возвращает пациентов, которых наблюдает работник workerId.
    /// Бросает std::invalid_argument, если работника нет, и std::logic_error, если связи не заполнены.
    std::vector<const Patient*> GetPatientsOfWorker(const int workerId) const;

    /// Возвращает размещение по палатам (номер палаты -> пациенты); пустые палаты включены.
    std::map<int, std::vector<const Patient*>> GetPatientsByWard() const;

private:
    /// Возвращает индекс работника по id; бросает std::invalid_argument, если не найден.
    std::size_t FindWorkerIndex(const int id) const;

    /// Возвращает индекс пациента по id; бросает std::invalid_argument, если не найден.
    std::size_t FindPatientIndex(const int id) const;

    /// Возвращает палату по номеру; бросает std::invalid_argument, если не найдена.
    const Ward& FindWard(const int number) const;

    std::vector<const MedicalWorker*> workers_;
    std::vector<Patient*> patients_;
    std::vector<Ward> wards_;
    std::optional<Matrix> links_;
};

#pragma once
#include <functional>
#include <vector>

class Patient;

/// Палата больницы с собственным списком находящихся в ней пациентов.
class Ward {
public:
    Ward(const int number, const int capacity);

    int GetNumber() const;
    int GetCapacity() const;

    void AddPatient(Patient& patient);
    void RemovePatient(const Patient& patient);
    std::vector<std::reference_wrapper<const Patient>> GetPatients() const;

private:
    int number_;
    int capacity_;
    std::vector<std::reference_wrapper<Patient>> patients_;
};

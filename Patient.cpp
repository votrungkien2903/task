#include "Patient.h"

Patient::Patient(const int id, const std::string& name, const std::string& diagnosis)
    : Person(id, name), diagnosis_(diagnosis), wardNumber_(NoWard) {}

int Patient::GetWardNumber() const { return wardNumber_; }

void Patient::SetWardNumber(const int wardNumber) { wardNumber_ = wardNumber; }

std::string Patient::GetInfo() const {
    const std::string ward = (wardNumber_ == NoWard) ? "не размещён" : "палата " + std::to_string(wardNumber_);
    return "Пациент [id=" + std::to_string(GetId()) + "] " + GetName() +
           ", диагноз: " + diagnosis_ + ", " + ward;
}

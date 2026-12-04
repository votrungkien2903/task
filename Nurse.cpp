#include "Nurse.h"

Nurse::Nurse(const int id, const std::string& name, const std::string& department)
    : MedicalWorker(id, name), department_(department) {}

std::string Nurse::GetInfo() const {
    return "Медсестра [id=" + std::to_string(GetId()) + "] " + GetName() +
           ", отделение: " + department_;
}

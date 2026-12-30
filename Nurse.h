#pragma once
#include <string>

#include "MedicalWorker.h"

/// Медицинская сестра: медицинский работник, закреплённый за отделением.
class Nurse : public MedicalWorker {
public:
    /// Конструктор: идентификатор, ФИО и название отделения.
    Nurse(const int id, const std::string name, const std::string department);

    /// Возвращает описание медсестры.
    std::string GetInfo() const override;

private:
    std::string department_;
};

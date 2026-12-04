#include <iomanip>
#include <iostream>
#include <string>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

#include "ConstantGenerator.h"
#include "Doctor.h"
#include "Exercise.h"
#include "Hospital.h"
#include "KeyboardGenerator.h"
#include "Nurse.h"
#include "Patient.h"
#include "RandomGenerator.h"

/// Выводит заголовок и список строк в стандартный поток вывода.
static void PrintLines(const std::string& title, const std::vector<std::string>& lines) {
    std::cout << "\n=== " << title << " ===\n";
    if (lines.empty()) std::cout << "  (нет)\n";
    for (const auto& line : lines) std::cout << "  " << line << '\n';
}

/// Выводит матрицу связей «работник - пациент» с подписями идентификаторов.
static void PrintLinks(const Hospital& hospital) {
    const auto workers = hospital.GetWorkers();
    const auto patients = hospital.GetPatients();
    const Matrix& links = hospital.GetLinks();

    std::cout << "\nМатрица связей (1 - работник наблюдает пациента):\n  id пациентов:  ";
    for (const auto* patient : patients) std::cout << std::setw(3) << patient->GetId();
    std::cout << '\n';
    for (std::size_t r = 0; r < workers.size(); ++r) {
        std::cout << "  id работника " << workers[r]->GetId() << ":";
        for (std::size_t c = 0; c < patients.size(); ++c) std::cout << std::setw(3) << links.Get(r, c);
        std::cout << '\n';
    }
}

/// Создаёт генератор по выбору пользователя. Владение указателем передаётся вызывающему коду.
static Generator* ChooseGenerator(const int choice, const Hospital& hospital) {
    if (choice == 1) return new ConstantGenerator(1);
    if (choice == 3) {
        const auto workers = hospital.GetWorkers();
        const auto patients = hospital.GetPatients();
        return new KeyboardGenerator([workers, patients](std::size_t r, std::size_t c) {
            int value = 0;
            std::cout << "  Работник id=" << workers[r]->GetId() << " наблюдает пациента id="
                      << patients[c]->GetId() << "? (1 - да, 0 - нет): ";
            if (!(std::cin >> value)) value = 0;
            return value;
        });
    }
    return new RandomGenerator(0, 1);
}

/// Точка входа: демонстрация работы библиотеки HospitalLib.
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    // Объекты создаются на стеке; Hospital хранит только невладеющие указатели на них.
    Doctor doctor1(1, "Иванов Иван Иванович", "Терапевт");
    Doctor doctor2(2, "Петрова Анна Сергеевна", "Хирург");
    Nurse nurse1(3, "Сидорова Мария Павловна", "Хирургическое отделение");
    Patient patient1(1, "Кузнецов Алексей", "Пневмония");
    Patient patient2(2, "Смирнова Ольга", "Аппендицит");
    Patient patient3(3, "Орлов Дмитрий", "Перелом руки");

    Hospital hospital;
    hospital.AddWorker(doctor1);
    hospital.AddWorker(doctor2);
    hospital.AddWorker(nurse1);
    hospital.AddPatient(patient1);
    hospital.AddPatient(patient2);
    hospital.AddPatient(patient3);
    hospital.AddWard(Ward(101, 2));
    hospital.AddWard(Ward(102, 1));
    hospital.AddWard(Ward(103, 3));
    hospital.PlacePatientInWard(1, 101);
    hospital.PlacePatientInWard(2, 102);
    hospital.PlacePatientInWard(3, 101);

    // Полиморфная коллекция указателей на базовый класс.
    std::vector<Person*> people = {&doctor1, &doctor2, &nurse1, &patient1, &patient2, &patient3};
    std::cout << "=== Все люди (итерация по коллекции указателей на базовый класс) ===\n";
    for (const Person* person : people) std::cout << person->GetInfo() << '\n';

    std::cout << "\nСпособ заполнения матрицы связей:\n"
                 "  1 - константа (все связи есть)\n"
                 "  2 - случайно\n"
                 "  3 - с клавиатуры\n"
                 "Ваш выбор: ";
    int choice = 2;
    if (!(std::cin >> choice)) choice = 2;

    // Генератор создаётся через обычный указатель и удаляется после завершения упражнения.
    Generator* generator = ChooseGenerator(choice, hospital);
    {
        Exercise exercise(hospital, *generator);
        exercise.Execute();
        PrintLinks(hospital);

        PrintLines("1. Медицинские работники", exercise.WorkersInfo());
        PrintLines("2. Работники, наблюдающие пациента id=3", exercise.WorkersOfPatientInfo(3));
        PrintLines("3. Пациенты", exercise.PatientsInfo());
        PrintLines("4. Пациенты работника id=2", exercise.PatientsOfWorkerInfo(2));
        PrintLines("5. Нахождение пациентов по палатам", exercise.WardsInfo());
    }
    delete generator;
    return 0;
}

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

/// Способ создания связей между медицинскими работниками и пациентами.
enum class GeneratorChoice {
    Constant = 1,
    Random = 2,
    Keyboard = 3
};

static void PrintLines(const std::string& title, const std::vector<std::string>& lines) {
    std::cout << "\n=== " << title << " ===\n";
    if (lines.empty()) std::cout << "  (нет)\n";
    for (const auto& line : lines) std::cout << "  " << line << '\n';
}

static void PrintPersonInfo(const Person& person) {
    std::cout << person.GetInfo() << '\n';
}

static void PrintAssignments(const Hospital& hospital) {
    std::cout << "\nСвязи между медицинскими работниками и пациентами:\n";
    for (const auto& workerReference : hospital.GetWorkers()) {
        const MedicalWorker& worker = workerReference.get();
        std::cout << "  " << worker.GetName() << ":";
        const auto patients = worker.GetPatients();
        if (patients.empty()) std::cout << " нет пациентов";
        for (const auto& patientReference : patients) {
            const Patient& patient = patientReference.get();
            std::cout << " [id=" << patient.GetId() << "] " << patient.GetName();
        }
        std::cout << '\n';
    }
}

static void RunExercise(Hospital& hospital, const Generator& generator) {
    Exercise exercise(hospital, generator);
    exercise.Execute();
    PrintAssignments(hospital);

    PrintLines("1. Медицинские работники", exercise.WorkersInfo());
    PrintLines("2. Работники, наблюдающие пациента id=3", exercise.WorkersOfPatientInfo(3));
    PrintLines("3. Пациенты", exercise.PatientsInfo());
    PrintLines("4. Пациенты работника id=2", exercise.PatientsOfWorkerInfo(2));
    PrintLines("5. Нахождение пациентов по палатам", exercise.WardsInfo());
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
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

    std::cout << "=== Все люди ===\n";
    PrintPersonInfo(doctor1);
    PrintPersonInfo(doctor2);
    PrintPersonInfo(nurse1);
    PrintPersonInfo(patient1);
    PrintPersonInfo(patient2);
    PrintPersonInfo(patient3);

    std::cout << "\nСпособ создания связей:\n"
                 "  " << static_cast<int>(GeneratorChoice::Constant) << " - все работники наблюдают всех пациентов\n"
                 "  " << static_cast<int>(GeneratorChoice::Random) << " - случайное распределение\n"
                 "  " << static_cast<int>(GeneratorChoice::Keyboard) << " - ввод с клавиатуры\n"
                 "Ваш выбор: ";
    int input = static_cast<int>(GeneratorChoice::Random);
    if (!(std::cin >> input)) input = static_cast<int>(GeneratorChoice::Random);

    switch (static_cast<GeneratorChoice>(input)) {
    case GeneratorChoice::Constant: {
        const ConstantGenerator generator(1);
        RunExercise(hospital, generator);
        break;
    }
    case GeneratorChoice::Keyboard: {
        const auto workers = hospital.GetWorkers();
        const auto patients = hospital.GetPatients();
        const KeyboardGenerator generator([workers, patients](std::size_t workerIndex, std::size_t patientIndex) {
            int value = 0;
            std::cout << "  Работник " << workers[workerIndex].get().GetName()
                      << " наблюдает пациента " << patients[patientIndex].get().GetName()
                      << "? (1 - да, 0 - нет): ";
            if (!(std::cin >> value)) value = 0;
            return value;
        });
        RunExercise(hospital, generator);
        break;
    }
    case GeneratorChoice::Random:
    default: {
        const RandomGenerator generator(0, 1);
        RunExercise(hospital, generator);
        break;
    }
    }
    return 0;
}

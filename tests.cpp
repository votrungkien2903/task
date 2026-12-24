#include <iostream>
#include <stdexcept>
#include <vector>

#include "ConstantGenerator.h"
#include "Doctor.h"
#include "Exercise.h"
#include "Hospital.h"
#include "KeyboardGenerator.h"
#include "Nurse.h"
#include "Patient.h"
#include "RandomGenerator.h"

static int failures = 0;

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            ++failures;                                                          \
            std::cerr << "ПРОВАЛ: " #cond " (строка " << __LINE__ << ")\\n";     \
        }                                                                        \
    } while (0)

#define CHECK_THROWS(expr, ExType)                                               \
    do {                                                                         \
        bool thrown = false;                                                     \
        try { expr; } catch (const ExType&) { thrown = true; }                   \
        CHECK(thrown);                                                           \
    } while (0)

struct HospitalFixture {
    Doctor doctor{1, "Врач1", "Терапевт"};
    Nurse nurse{2, "Сестра1", "Терапия"};
    Patient patient1{1, "Пациент1", "Грипп"};
    Patient patient2{2, "Пациент2", "Ангина"};
    Hospital hospital;

    HospitalFixture() {
        hospital.AddWorker(doctor);
        hospital.AddWorker(nurse);
        hospital.AddPatient(patient1);
        hospital.AddPatient(patient2);
        hospital.AddWard(Ward(10, 1));
        hospital.AddWard(Ward(20, 2));
    }
};

static void TestPolymorphicInfo() {
    Doctor doctor(1, "Иванов", "Хирург");
    Nurse nurse(2, "Петрова", "Терапия");
    Patient patient(1, "Сидоров", "Грипп");

    Person& person = doctor;
    CHECK(person.GetInfo().find("Хирург") != std::string::npos);
    Person& nursePerson = nurse;
    CHECK(nursePerson.GetInfo().find("Терапия") != std::string::npos);
    Person& patientPerson = patient;
    CHECK(patientPerson.GetInfo().find("не размещён") != std::string::npos);
}

static void TestGenerators() {
    CHECK(ConstantGenerator(1).IsAssigned(0, 0));
    CHECK(!ConstantGenerator(0).IsAssigned(2, 3));

    RandomGenerator random(0, 1);
    bool sawAssigned = false;
    bool sawUnassigned = false;
    for (int i = 0; i < 500; ++i) {
        const bool assigned = random.IsAssigned(0, 0);
        sawAssigned = sawAssigned || assigned;
        sawUnassigned = sawUnassigned || !assigned;
    }
    CHECK(sawAssigned && sawUnassigned);
    CHECK_THROWS(RandomGenerator(5, 1), std::invalid_argument);

    int counter = 0;
    KeyboardGenerator keyboard([&counter](std::size_t, std::size_t) { return ++counter; });
    CHECK(keyboard.IsAssigned(0, 0));
    CHECK(keyboard.IsAssigned(0, 1));
    CHECK(keyboard.IsAssigned(1, 0));
    CHECK(keyboard.IsAssigned(1, 1));
    CHECK_THROWS(KeyboardGenerator(nullptr), std::invalid_argument);
}

static void TestWards() {
    HospitalFixture fixture;
    Hospital& hospital = fixture.hospital;
    hospital.PlacePatientInWard(1, 10);
    CHECK(fixture.patient1.GetWardNumber() == 10);
    CHECK(hospital.GetPatientsByWard().at(10).size() == 1);
    CHECK_THROWS(hospital.PlacePatientInWard(2, 10), std::runtime_error);

    hospital.PlacePatientInWard(2, 20);
    hospital.PlacePatientInWard(1, 20);
    CHECK(hospital.GetPatientsByWard().at(10).empty());
    CHECK(hospital.GetPatientsByWard().at(20).size() == 2);
    CHECK_THROWS(hospital.PlacePatientInWard(1, 999), std::invalid_argument);
    CHECK_THROWS(hospital.PlacePatientInWard(99, 10), std::invalid_argument);
}

static void TestDuplicates() {
    HospitalFixture fixture;
    Doctor duplicateWorker(1, "Дубль", "X");
    Patient duplicatePatient(1, "Дубль", "X");
    CHECK_THROWS(fixture.hospital.AddWorker(duplicateWorker), std::invalid_argument);
    CHECK_THROWS(fixture.hospital.AddPatient(duplicatePatient), std::invalid_argument);
    CHECK_THROWS(fixture.hospital.AddWard(Ward(10, 3)), std::invalid_argument);
    CHECK_THROWS(fixture.hospital.AddWard(Ward(30, 0)), std::invalid_argument);
}

static void TestVectorLinks() {
    HospitalFixture fixture;
    Hospital& hospital = fixture.hospital;

    ConstantGenerator all(1);
    hospital.FillLinks(all);
    CHECK(hospital.GetWorkersOfPatient(1).size() == 2);
    CHECK(hospital.GetPatientsOfWorker(1).size() == 2);
    CHECK(fixture.doctor.GetPatients().size() == 2);
    CHECK(fixture.patient1.GetWorkers().size() == 2);

    KeyboardGenerator diagonal([](std::size_t workerIndex, std::size_t patientIndex) {
        return workerIndex == patientIndex ? 1 : 0;
    });
    hospital.FillLinks(diagonal);
    const auto workers = hospital.GetWorkersOfPatient(2);
    CHECK(workers.size() == 1 && workers[0].get().GetId() == 2);
    const auto patients = hospital.GetPatientsOfWorker(1);
    CHECK(patients.size() == 1 && patients[0].get().GetId() == 1);
    CHECK_THROWS(hospital.GetWorkersOfPatient(99), std::invalid_argument);
    CHECK_THROWS(hospital.GetPatientsOfWorker(99), std::invalid_argument);

    Patient extraPatient(3, "Пациент3", "Ожог");
    hospital.AddPatient(extraPatient);
    CHECK(hospital.GetWorkersOfPatient(3).empty());

    Hospital empty;
    CHECK_THROWS(empty.FillLinks(all), std::logic_error);
}

static void TestExercise() {
    HospitalFixture fixture;
    fixture.hospital.PlacePatientInWard(1, 10);

    KeyboardGenerator generator([](std::size_t workerIndex, std::size_t patientIndex) {
        return workerIndex == patientIndex ? 1 : 0;
    });
    Exercise exercise(fixture.hospital, generator);
    exercise.Execute();

    CHECK(exercise.WorkersInfo().size() == 2);
    CHECK(exercise.PatientsInfo().size() == 2);
    CHECK(exercise.WorkersOfPatientInfo(1).size() == 1);
    CHECK(exercise.PatientsOfWorkerInfo(2).size() == 1);
    const auto wards = exercise.WardsInfo();
    CHECK(wards.size() == 2 && wards[1].find("свободна") != std::string::npos);
}

int main() {
    TestPolymorphicInfo();
    TestGenerators();
    TestWards();
    TestDuplicates();
    TestVectorLinks();
    TestExercise();
    std::cout << (failures == 0 ? "Все тесты пройдены\\n" : "Есть ошибки\\n");
    return failures == 0 ? 0 : 1;
}

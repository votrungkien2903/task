#include <iostream>
#include <stdexcept>
#include <vector>

#include "ConstantGenerator.h"
#include "Doctor.h"
#include "Exercise.h"
#include "Hospital.h"
#include "KeyboardGenerator.h"
#include "Matrix.h"
#include "Nurse.h"
#include "Patient.h"
#include "RandomGenerator.h"

static int failures = 0;

#define CHECK(cond)                                                              \
    do {                                                                         \
        if (!(cond)) {                                                           \
            ++failures;                                                          \
            std::cerr << "ПРОВАЛ: " #cond " (строка " << __LINE__ << ")\n";     \
        }                                                                        \
    } while (0)

#define CHECK_THROWS(expr, ExType)                                               \
    do {                                                                         \
        bool thrown = false;                                                     \
        try { expr; } catch (const ExType&) { thrown = true; }                   \
        CHECK(thrown);                                                           \
    } while (0)

/// Фикстура хранит объекты на стеке; Hospital содержит только невладеющие указатели.
/// Поля с объектами объявлены раньше Hospital, поэтому они живут дольше него.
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

    Person* person = &doctor;
    CHECK(person->GetInfo().find("Хирург") != std::string::npos);
    person = &nurse;
    CHECK(person->GetInfo().find("Терапия") != std::string::npos);
    person = &patient;
    CHECK(person->GetInfo().find("не размещён") != std::string::npos);
}

static void TestMatrix() {
    Matrix m(2, 3);
    CHECK(m.GetRows() == 2 && m.GetCols() == 3 && m.Get(1, 2) == 0);
    m.Set(1, 2, 5);
    CHECK(m.Get(1, 2) == 5);
    CHECK_THROWS(m.Get(2, 0), std::out_of_range);
    CHECK_THROWS(m.Set(0, 3, 1), std::out_of_range);
    CHECK_THROWS(Matrix(0, 3), std::invalid_argument);
}

static void TestGenerators() {
    Matrix m(2, 2);
    ConstantGenerator(7).Fill(m);
    CHECK(m.Get(0, 0) == 7 && m.Get(1, 1) == 7);

    Matrix big(20, 20);
    RandomGenerator(0, 1).Fill(big);
    bool zero = false, one = false, inRange = true;
    for (std::size_t r = 0; r < 20; ++r)
        for (std::size_t c = 0; c < 20; ++c) {
            int v = big.Get(r, c);
            zero = zero || v == 0;
            one = one || v == 1;
            inRange = inRange && (v == 0 || v == 1);
        }
    CHECK(zero && one && inRange);
    CHECK_THROWS(RandomGenerator(5, 1), std::invalid_argument);

    int counter = 0;
    KeyboardGenerator k([&counter](std::size_t, std::size_t) { return ++counter; });
    k.Fill(m);
    CHECK(m.Get(0, 0) == 1 && m.Get(0, 1) == 2 && m.Get(1, 1) == 4);
    CHECK_THROWS(KeyboardGenerator(nullptr), std::invalid_argument);
}

static void TestWards() {
    HospitalFixture fixture;
    Hospital& h = fixture.hospital;
    h.PlacePatientInWard(1, 10);
    CHECK_THROWS(h.PlacePatientInWard(2, 10), std::runtime_error);
    h.PlacePatientInWard(2, 20);
    auto byWard = h.GetPatientsByWard();
    CHECK(byWard.size() == 2 && byWard[10].size() == 1 && byWard[20].size() == 1);
    h.PlacePatientInWard(1, 20);
    CHECK(h.GetPatientsByWard()[10].empty());
    CHECK_THROWS(h.PlacePatientInWard(1, 999), std::invalid_argument);
    CHECK_THROWS(h.PlacePatientInWard(99, 10), std::invalid_argument);
}

static void TestDuplicates() {
    HospitalFixture fixture;
    Hospital& h = fixture.hospital;
    Doctor duplicateWorker(1, "Дубль", "X");
    Patient duplicatePatient(1, "Дубль", "X");
    CHECK_THROWS(h.AddWorker(duplicateWorker), std::invalid_argument);
    CHECK_THROWS(h.AddPatient(duplicatePatient), std::invalid_argument);
    CHECK_THROWS(h.AddWard(Ward(10, 3)), std::invalid_argument);
    CHECK_THROWS(h.AddWard(Ward(30, 0)), std::invalid_argument);
}

static void TestLinks() {
    HospitalFixture fixture;
    Hospital& h = fixture.hospital;
    CHECK_THROWS(h.GetLinks(), std::logic_error);
    CHECK_THROWS(h.GetWorkersOfPatient(1), std::logic_error);

    ConstantGenerator all(1);
    h.FillLinks(all);
    CHECK(h.GetWorkersOfPatient(1).size() == 2 && h.GetPatientsOfWorker(1).size() == 2);

    KeyboardGenerator diagonal([](std::size_t r, std::size_t c) { return r == c ? 1 : 0; });
    h.FillLinks(diagonal);
    auto workers = h.GetWorkersOfPatient(2);
    CHECK(workers.size() == 1 && workers[0]->GetId() == 2);
    auto patients = h.GetPatientsOfWorker(1);
    CHECK(patients.size() == 1 && patients[0]->GetId() == 1);
    CHECK_THROWS(h.GetWorkersOfPatient(99), std::invalid_argument);
    CHECK_THROWS(h.GetPatientsOfWorker(99), std::invalid_argument);

    Patient extraPatient(3, "Пациент3", "Ожог");
    h.AddPatient(extraPatient);
    CHECK_THROWS(h.GetLinks(), std::logic_error);

    Hospital empty;
    CHECK_THROWS(empty.FillLinks(all), std::logic_error);
}

static void TestExercise() {
    HospitalFixture fixture;
    Hospital& h = fixture.hospital;
    h.PlacePatientInWard(1, 10);

    KeyboardGenerator generator([](std::size_t r, std::size_t c) { return r == c ? 1 : 0; });
    Exercise e(h, generator);
    CHECK_THROWS(e.WorkersOfPatientInfo(1), std::logic_error);
    e.Execute();
    CHECK(e.WorkersInfo().size() == 2);
    CHECK(e.PatientsInfo().size() == 2);
    CHECK(e.WorkersOfPatientInfo(1).size() == 1);
    CHECK(e.PatientsOfWorkerInfo(2).size() == 1);
    auto wards = e.WardsInfo();
    CHECK(wards.size() == 3 && wards[2].find("свободна") != std::string::npos);
}

int main() {
    TestPolymorphicInfo();
    TestMatrix();
    TestGenerators();
    TestWards();
    TestDuplicates();
    TestLinks();
    TestExercise();
    std::cout << (failures == 0 ? "Все тесты пройдены\n" : "Есть ошибки\n");
    return failures == 0 ? 0 : 1;
}

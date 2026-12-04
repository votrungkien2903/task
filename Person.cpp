#include "Person.h"

Person::Person(const int id, const std::string& name) : id_(id), name_(name) {}

int Person::GetId() const { return id_; }

const std::string& Person::GetName() const { return name_; }

#include "Ward.h"

Ward::Ward(const int number, const int capacity) : number_(number), capacity_(capacity) {}

int Ward::GetNumber() const { return number_; }

int Ward::GetCapacity() const { return capacity_; }

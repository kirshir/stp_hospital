#pragma once

#include <string>
#include <vector>

#include "domain/Doctor.h"

class DoctorRepository;

class DoctorService {
public:
    explicit DoctorService(DoctorRepository& doctors);

    std::vector<Doctor> listDoctors();
    std::vector<Doctor> listDoctorsBySpecialization(const std::string& specialization);
    std::vector<std::string> listSpecializations();
    Doctor getDoctor(long long id);

private:
    DoctorRepository& doctors_;
};

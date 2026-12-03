#include "service/DoctorService.h"

#include <optional>

#include "common/AppException.h"
#include "repository/DoctorRepository.h"

DoctorService::DoctorService(DoctorRepository& doctors) : doctors_(doctors) {}

std::vector<Doctor> DoctorService::listDoctors() {
    return doctors_.listAll();
}

std::vector<Doctor> DoctorService::listDoctorsBySpecialization(const std::string& specialization) {
    if (specialization.empty()) {
        return doctors_.listAll();
    }
    return doctors_.listBySpecialization(specialization);
}

std::vector<std::string> DoctorService::listSpecializations() {
    return doctors_.listSpecializations();
}

Doctor DoctorService::getDoctor(long long id) {
    const std::optional<Doctor> doctor = doctors_.findById(id);
    if (!doctor) {
        throw ValidationError("Врач не найден");
    }
    return *doctor;
}

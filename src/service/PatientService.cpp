#include "service/PatientService.h"

#include "common/AppException.h"
#include "repository/PatientRepository.h"

PatientService::PatientService(PatientRepository& patients) : patients_(patients) {}

Patient PatientService::registerPatient(const std::string& fullName,
                                        const std::string& phone,
                                        const std::string& email) {
    Patient(0, fullName, phone, email);
    return patients_.create(fullName, phone, email);
}

Patient PatientService::updatePatient(long long id,
                                      const std::string& fullName,
                                      const std::string& phone,
                                      const std::string& email) {
    std::optional<Patient> patient = patients_.findById(id);
    if (!patient) {
        throw ValidationError("Пациент не найден");
    }

    patient->updateProfile(fullName, phone, email);
    patients_.update(*patient);
    return *patient;
}

void PatientService::deletePatient(long long id) {
    if (!patients_.findById(id)) {
        throw ValidationError("Пациент не найден");
    }
    patients_.remove(id);
}

std::optional<Patient> PatientService::findById(long long id) {
    return patients_.findById(id);
}

std::optional<Patient> PatientService::findByPhone(const std::string& phone) {
    return patients_.findByPhone(phone);
}

std::vector<Patient> PatientService::listPatients() {
    return patients_.listAll();
}

#include "domain/Patient.h"

#include <utility>

#include "common/AppException.h"

Patient::Patient(long long id, std::string fullName, std::string phone, std::string email)
    : id_(id), fullName_(std::move(fullName)), phone_(std::move(phone)), email_(std::move(email)) {
    if (id_ < 0) {
        throw ValidationError("Некорректный идентификатор пациента");
    }
    if (fullName_.empty()) {
        throw ValidationError("ФИО пациента не может быть пустым");
    }
    if (phone_.empty()) {
        throw ValidationError("Телефон пациента не может быть пустым");
    }
}

long long Patient::id() const {
    return id_;
}

const std::string& Patient::fullName() const {
    return fullName_;
}

const std::string& Patient::phone() const {
    return phone_;
}

const std::string& Patient::email() const {
    return email_;
}

void Patient::updateProfile(std::string fullName, std::string phone, std::string email) {
    if (fullName.empty()) {
        throw ValidationError("ФИО пациента не может быть пустым");
    }
    if (phone.empty()) {
        throw ValidationError("Телефон пациента не может быть пустым");
    }
    fullName_ = std::move(fullName);
    phone_ = std::move(phone);
    email_ = std::move(email);
}

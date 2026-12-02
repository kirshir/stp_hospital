#include "domain/Doctor.h"

#include <utility>

#include "common/AppException.h"

Doctor::Doctor(long long id,
               std::string fullName,
               std::string specialization,
               std::string room,
               std::chrono::minutes workStart,
               std::chrono::minutes workEnd)
    : id_(id),
      fullName_(std::move(fullName)),
      specialization_(std::move(specialization)),
      room_(std::move(room)),
      workStart_(workStart),
      workEnd_(workEnd) {
    if (id_ < 0) {
        throw ValidationError("Некорректный идентификатор врача");
    }
    if (fullName_.empty() || specialization_.empty() || room_.empty()) {
        throw ValidationError("Данные врача заполнены не полностью");
    }
    if (workStart_ >= workEnd_) {
        throw ValidationError("Рабочие часы врача заданы некорректно");
    }
}

long long Doctor::id() const {
    return id_;
}

const std::string& Doctor::fullName() const {
    return fullName_;
}

const std::string& Doctor::specialization() const {
    return specialization_;
}

const std::string& Doctor::room() const {
    return room_;
}

std::chrono::minutes Doctor::workStart() const {
    return workStart_;
}

std::chrono::minutes Doctor::workEnd() const {
    return workEnd_;
}

bool Doctor::worksAt(std::chrono::minutes time) const {
    return time >= workStart_ && time < workEnd_;
}

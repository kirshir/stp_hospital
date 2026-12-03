#pragma once

#include <optional>

#include <QDialog>

#include "domain/Patient.h"

class QLineEdit;
class PatientService;

class ProfileDialog : public QDialog {
    Q_OBJECT

public:
    ProfileDialog(PatientService& patients, const Patient& patient, QWidget* parent = nullptr);

    std::optional<Patient> updatedPatient() const;

private:
    void submit();

    PatientService& patients_;
    Patient patient_;
    std::optional<Patient> updatedPatient_;
    QLineEdit* fullNameEdit_;
    QLineEdit* phoneEdit_;
    QLineEdit* emailEdit_;
};

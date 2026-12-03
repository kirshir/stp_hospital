#pragma once

#include <optional>

#include <QDialog>
#include <QString>

#include "domain/Patient.h"

class QLineEdit;
class PatientService;

class RegisterDialog : public QDialog {
    Q_OBJECT

public:
    explicit RegisterDialog(PatientService& patients,
                            const QString& phone = QString(),
                            QWidget* parent = nullptr);

    std::optional<Patient> patient() const;

private:
    void submit();

    PatientService& patients_;
    std::optional<Patient> patient_;
    QLineEdit* fullNameEdit_;
    QLineEdit* phoneEdit_;
    QLineEdit* emailEdit_;
};

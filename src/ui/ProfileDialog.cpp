#include "ui/ProfileDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

#include "service/PatientService.h"

ProfileDialog::ProfileDialog(PatientService& patients,
                             const Patient& patient,
                             QWidget* parent)
    : QDialog(parent), patients_(patients), patient_(patient) {
    setWindowTitle("Редактирование профиля");
    setModal(true);

    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout;

    fullNameEdit_ = new QLineEdit(QString::fromStdString(patient_.fullName()), this);
    phoneEdit_ = new QLineEdit(QString::fromStdString(patient_.phone()), this);
    emailEdit_ = new QLineEdit(QString::fromStdString(patient_.email()), this);

    form->addRow("ФИО:", fullNameEdit_);
    form->addRow("Телефон:", phoneEdit_);
    form->addRow("Email:", emailEdit_);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Save)->setText("Сохранить");
    buttons->button(QDialogButtonBox::Cancel)->setText("Отмена");

    connect(buttons, &QDialogButtonBox::accepted, this, &ProfileDialog::submit);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    layout->addLayout(form);
    layout->addWidget(buttons);
    setMinimumWidth(420);
}

std::optional<Patient> ProfileDialog::updatedPatient() const {
    return updatedPatient_;
}

void ProfileDialog::submit() {
    try {
        updatedPatient_ = patients_.updatePatient(
            patient_.id(),
            fullNameEdit_->text().trimmed().toStdString(),
            phoneEdit_->text().trimmed().toStdString(),
            emailEdit_->text().trimmed().toStdString());
        accept();
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка сохранения", QString::fromStdString(error.what()));
    }
}

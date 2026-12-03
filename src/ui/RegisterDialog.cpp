#include "ui/RegisterDialog.h"

#include <QDialogButtonBox>
#include <QFormLayout>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QVBoxLayout>

#include "service/PatientService.h"

RegisterDialog::RegisterDialog(PatientService& patients,
                               const QString& phone,
                               QWidget* parent)
    : QDialog(parent), patients_(patients) {
    setWindowTitle("Регистрация пациента");
    setModal(true);

    auto* layout = new QVBoxLayout(this);
    auto* form = new QFormLayout;

    fullNameEdit_ = new QLineEdit(this);
    fullNameEdit_->setPlaceholderText("Иванов Иван Иванович");

    phoneEdit_ = new QLineEdit(phone, this);
    phoneEdit_->setPlaceholderText("+7 999 123-45-67");

    emailEdit_ = new QLineEdit(this);
    emailEdit_->setPlaceholderText("patient@example.com");

    form->addRow("ФИО:", fullNameEdit_);
    form->addRow("Телефон:", phoneEdit_);
    form->addRow("Email:", emailEdit_);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText("Зарегистрироваться");
    buttons->button(QDialogButtonBox::Cancel)->setText("Отмена");

    connect(buttons, &QDialogButtonBox::accepted, this, &RegisterDialog::submit);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);

    layout->addLayout(form);
    layout->addWidget(buttons);
    setMinimumWidth(420);
}

std::optional<Patient> RegisterDialog::patient() const {
    return patient_;
}

void RegisterDialog::submit() {
    try {
        patient_ = patients_.registerPatient(
            fullNameEdit_->text().trimmed().toStdString(),
            phoneEdit_->text().trimmed().toStdString(),
            emailEdit_->text().trimmed().toStdString());
        accept();
    } catch (const std::exception& error) {
        QMessageBox::warning(this, "Ошибка регистрации", QString::fromStdString(error.what()));
    }
}

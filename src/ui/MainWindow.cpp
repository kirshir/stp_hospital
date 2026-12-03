#include "ui/MainWindow.h"

#include <optional>
#include <utility>

#include <QAbstractItemView>
#include <QComboBox>
#include <QDate>
#include <QDateEdit>
#include <QDialog>
#include <QFont>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPushButton>
#include <QSignalBlocker>
#include <QStackedWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTabWidget>
#include <QVariant>
#include <QVBoxLayout>
#include <QWidget>

#include "domain/AppointmentInfo.h"
#include "domain/AppointmentStatus.h"
#include "service/AppointmentService.h"
#include "service/DoctorService.h"
#include "service/PatientService.h"
#include "ui/ProfileDialog.h"
#include "ui/RegisterDialog.h"

namespace {

QString statusText(AppointmentStatus status) {
    switch (status) {
        case AppointmentStatus::Booked:
            return "Активна";
        case AppointmentStatus::Cancelled:
            return "Отменена";
        case AppointmentStatus::Completed:
            return "Завершена";
    }
    return "Неизвестно";
}

QString slotTime(const TimeSlot& slot) {
    const std::string start = TimeSlot::format(slot.start());
    const std::string end = TimeSlot::format(slot.end());
    return QString::fromStdString(start.substr(11) + " – " + end.substr(11));
}

QString appointmentTime(const TimeSlot& slot) {
    const std::string start = TimeSlot::format(slot.start());
    const std::string end = TimeSlot::format(slot.end());
    return QString::fromStdString(start) + " – " + QString::fromStdString(end.substr(11));
}

TimeSlot::TimePoint dayStart(const QDate& date) {
    return TimeSlot::dateAtMidnight(date.year(), date.month(), date.day());
}

}

MainWindow::MainWindow(PatientService& patients,
                       DoctorService& doctors,
                       AppointmentService& appointments,
                       QWidget* parent)
    : QMainWindow(parent),
      patients_(patients),
      doctorsService_(doctors),
      appointmentsService_(appointments) {
    setupUi();
    showLoginPage();
}

void MainWindow::setupUi() {
    setWindowTitle("Поликлиника");
    resize(960, 680);
    setMinimumSize(800, 560);

    pages_ = new QStackedWidget(this);
    loginPage_ = createLoginPage();
    mainPage_ = createMainPage();
    pages_->addWidget(loginPage_);
    pages_->addWidget(mainPage_);

    setCentralWidget(pages_);
}

QWidget* MainWindow::createLoginPage() {
    auto* page = new QWidget;
    auto* outer = new QVBoxLayout(page);

    auto* card = new QGroupBox("Вход в систему", page);
    card->setMaximumWidth(460);
    auto* form = new QVBoxLayout(card);

    auto* title = new QLabel("Поликлиника", card);
    QFont titleFont = title->font();
    titleFont.setPointSize(22);
    titleFont.setBold(true);
    title->setFont(titleFont);
    title->setAlignment(Qt::AlignCenter);

    auto* subtitle = new QLabel("Войдите по номеру телефона или зарегистрируйтесь", card);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setWordWrap(true);

    loginPhoneEdit_ = new QLineEdit(card);
    loginPhoneEdit_->setPlaceholderText("+7 999 123-45-67");

    auto* loginButton = new QPushButton("Войти", card);
    loginButton->setDefault(true);
    auto* registerButton = new QPushButton("Зарегистрироваться", card);

    connect(loginButton, &QPushButton::clicked, this, &MainWindow::attemptLogin);
    connect(registerButton, &QPushButton::clicked, this, &MainWindow::openRegistration);
    connect(loginPhoneEdit_, &QLineEdit::returnPressed, this, &MainWindow::attemptLogin);

    form->addWidget(title);
    form->addWidget(subtitle);
    form->addSpacing(12);
    form->addWidget(loginPhoneEdit_);
    form->addWidget(loginButton);
    form->addWidget(registerButton);

    outer->addStretch();
    outer->addWidget(card, 0, Qt::AlignHCenter);
    outer->addStretch();
    return page;
}

QWidget* MainWindow::createMainPage() {
    auto* page = new QWidget;
    auto* layout = new QVBoxLayout(page);

    auto* header = new QHBoxLayout;
    auto* title = new QLabel("Поликлиника", page);
    QFont titleFont = title->font();
    titleFont.setPointSize(18);
    titleFont.setBold(true);
    title->setFont(titleFont);

    patientLabel_ = new QLabel("Не выполнен вход", page);
    auto* logoutButton = new QPushButton("Выйти", page);
    connect(logoutButton, &QPushButton::clicked, this, &MainWindow::logout);

    header->addWidget(title);
    header->addStretch();
    header->addWidget(patientLabel_);
    header->addWidget(logoutButton);
    layout->addLayout(header);

    tabs_ = new QTabWidget(page);
    tabs_->addTab(createBookingTab(), "Запись на приём");
    tabs_->addTab(createAppointmentsTab(), "Мои записи");
    tabs_->addTab(createProfileTab(), "Профиль");
    tabs_->setCurrentIndex(0);
    layout->addWidget(tabs_, 1);

    return page;
}

QWidget* MainWindow::createProfileTab() {
    auto* tab = new QWidget;
    auto* layout = new QVBoxLayout(tab);

    auto* group = new QGroupBox("Личные данные", tab);
    auto* form = new QFormLayout(group);
    profileNameLabel_ = new QLabel(group);
    profilePhoneLabel_ = new QLabel(group);
    profileEmailLabel_ = new QLabel(group);
    profileNameLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    profilePhoneLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    profileEmailLabel_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    form->addRow("ФИО:", profileNameLabel_);
    form->addRow("Телефон:", profilePhoneLabel_);
    form->addRow("Email:", profileEmailLabel_);
    layout->addWidget(group);

    auto* buttons = new QHBoxLayout;
    auto* editButton = new QPushButton("Редактировать профиль", tab);
    auto* deleteButton = new QPushButton("Удалить аккаунт", tab);
    connect(editButton, &QPushButton::clicked, this, &MainWindow::editProfile);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::deleteAccount);
    buttons->addWidget(editButton);
    buttons->addWidget(deleteButton);
    buttons->addStretch();
    layout->addLayout(buttons);

    layout->addStretch();
    return tab;
}

QWidget* MainWindow::createBookingTab() {
    auto* tab = new QWidget;
    auto* layout = new QVBoxLayout(tab);

    auto* filterGroup = new QGroupBox("Врач и дата", tab);
    auto* form = new QFormLayout(filterGroup);
    specializationCombo_ = new QComboBox(filterGroup);
    doctorCombo_ = new QComboBox(filterGroup);

    dateEdit_ = new QDateEdit(QDate::currentDate().addDays(1), filterGroup);
    dateEdit_->setCalendarPopup(true);
    dateEdit_->setDisplayFormat("dd.MM.yyyy");
    dateEdit_->setMinimumDate(QDate::currentDate());

    form->addRow("Специальность:", specializationCombo_);
    form->addRow("Врач:", doctorCombo_);
    form->addRow("Дата приёма:", dateEdit_);
    layout->addWidget(filterGroup);

    auto* slotsGroup = new QGroupBox("Свободное время", tab);
    auto* slotsLayout = new QVBoxLayout(slotsGroup);
    slotsList_ = new QListWidget(slotsGroup);
    slotsList_->setSelectionMode(QAbstractItemView::SingleSelection);
    slotsList_->setMinimumHeight(220);
    slotsHintLabel_ = new QLabel("Выберите врача и дату", slotsGroup);
    slotsHintLabel_->setStyleSheet("color: #666;");
    bookButton_ = new QPushButton("Записаться на выбранное время", slotsGroup);
    bookButton_->setEnabled(false);

    auto* bookRow = new QHBoxLayout;
    bookRow->addStretch();
    bookRow->addWidget(bookButton_);

    slotsLayout->addWidget(slotsList_, 1);
    slotsLayout->addWidget(slotsHintLabel_);
    slotsLayout->addLayout(bookRow);
    layout->addWidget(slotsGroup, 1);

    connect(specializationCombo_,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            [this](int) { loadDoctors(); });
    connect(doctorCombo_,
            QOverload<int>::of(&QComboBox::currentIndexChanged),
            this,
            [this](int) { loadSlots(); });
    connect(dateEdit_, &QDateEdit::dateChanged, this, [this](const QDate&) { loadSlots(); });
    connect(bookButton_, &QPushButton::clicked, this, &MainWindow::bookSelectedSlot);
    connect(slotsList_,
            &QListWidget::itemDoubleClicked,
            this,
            [this](QListWidgetItem*) { bookSelectedSlot(); });

    return tab;
}

QWidget* MainWindow::createAppointmentsTab() {
    auto* tab = new QWidget;
    auto* layout = new QVBoxLayout(tab);

    appointmentsTable_ = new QTableWidget(0, 5, tab);
    appointmentsTable_->setHorizontalHeaderLabels(
        {"Дата и время", "Врач", "Специальность", "Кабинет", "Статус"});
    appointmentsTable_->verticalHeader()->setVisible(false);
    appointmentsTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    appointmentsTable_->setSelectionMode(QAbstractItemView::SingleSelection);
    appointmentsTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    appointmentsTable_->setAlternatingRowColors(true);
    appointmentsTable_->horizontalHeader()->setStretchLastSection(true);
    layout->addWidget(appointmentsTable_, 1);

    auto* buttons = new QHBoxLayout;
    auto* refreshButton = new QPushButton("Обновить", tab);
    auto* cancelButton = new QPushButton("Отменить выбранную запись", tab);
    connect(refreshButton, &QPushButton::clicked, this, &MainWindow::refreshAppointments);
    connect(cancelButton, &QPushButton::clicked, this, &MainWindow::cancelSelectedAppointment);
    buttons->addWidget(refreshButton);
    buttons->addWidget(cancelButton);
    buttons->addStretch();
    layout->addLayout(buttons);

    return tab;
}

void MainWindow::attemptLogin() {
    const QString phone = loginPhoneEdit_->text().trimmed();
    if (phone.isEmpty()) {
        QMessageBox::warning(this, "Вход", "Введите номер телефона.");
        return;
    }

    try {
        const std::optional<Patient> patient = patients_.findByPhone(phone.toStdString());
        if (!patient) {
            QMessageBox::warning(
                this,
                "Вход",
                "Пациент с таким телефоном не найден. Зарегистрируйтесь.");
            return;
        }

        patient_ = *patient;
        showMainPage();
    } catch (const std::exception& error) {
        showError(error);
    }
}

void MainWindow::openRegistration() {
    RegisterDialog dialog(patients_, loginPhoneEdit_->text().trimmed(), this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    const std::optional<Patient> patient = dialog.patient();
    if (patient) {
        patient_ = *patient;
        showMainPage();
    }
}

void MainWindow::showMainPage() {
    dateEdit_->setMinimumDate(QDate::currentDate());
    if (dateEdit_->date() < QDate::currentDate()) {
        dateEdit_->setDate(QDate::currentDate().addDays(1));
    }

    pages_->setCurrentWidget(mainPage_);
    refreshPatientHeader();
    refreshProfile();
    refreshAppointments();
    loadSpecializations();
    tabs_->setCurrentIndex(0);
}

void MainWindow::showLoginPage() {
    patient_.reset();
    doctors_.clear();
    slots_.clear();

    if (slotsList_) {
        slotsList_->clear();
    }
    if (appointmentsTable_) {
        appointmentsTable_->setRowCount(0);
    }
    if (patientLabel_) {
        patientLabel_->setText("Не выполнен вход");
    }
    if (loginPhoneEdit_) {
        loginPhoneEdit_->clear();
        loginPhoneEdit_->setFocus();
    }
    if (tabs_) {
        tabs_->setCurrentIndex(0);
    }
    if (pages_) {
        pages_->setCurrentWidget(loginPage_);
    }
}

void MainWindow::refreshPatientHeader() {
    if (!patient_) {
        patientLabel_->setText("Не выполнен вход");
        return;
    }
    patientLabel_->setText(
        QString("Пациент: %1").arg(QString::fromStdString(patient_->fullName())));
}

void MainWindow::refreshProfile() {
    if (!patient_) {
        profileNameLabel_->setText("—");
        profilePhoneLabel_->setText("—");
        profileEmailLabel_->setText("—");
        return;
    }

    profileNameLabel_->setText(QString::fromStdString(patient_->fullName()));
    profilePhoneLabel_->setText(QString::fromStdString(patient_->phone()));
    profileEmailLabel_->setText(
        patient_->email().empty() ? "—" : QString::fromStdString(patient_->email()));
}

void MainWindow::loadSpecializations() {
    try {
        const std::vector<std::string> values = doctorsService_.listSpecializations();
        QSignalBlocker blocker(specializationCombo_);
        specializationCombo_->clear();
        specializationCombo_->addItem("Все специальности", QString());
        for (const std::string& value : values) {
            const QString text = QString::fromStdString(value);
            specializationCombo_->addItem(text, text);
        }
        specializationCombo_->setCurrentIndex(0);
    } catch (const std::exception& error) {
        showError(error);
    }

    loadDoctors();
}

void MainWindow::loadDoctors() {
    try {
        const QString specialization = specializationCombo_->currentData().toString();
        std::vector<Doctor> loaded = specialization.isEmpty()
                                         ? doctorsService_.listDoctors()
                                         : doctorsService_.listDoctorsBySpecialization(
                                               specialization.toStdString());
        doctors_ = std::move(loaded);

        QSignalBlocker blocker(doctorCombo_);
        doctorCombo_->clear();
        for (std::size_t index = 0; index < doctors_.size(); ++index) {
            const Doctor& doctor = doctors_[index];
            const QString text = QString::fromStdString(doctor.fullName()) + " — " +
                                 QString::fromStdString(doctor.specialization()) + ", каб. " +
                                 QString::fromStdString(doctor.room());
            doctorCombo_->addItem(text, static_cast<int>(index));
        }
        if (!doctors_.empty()) {
            doctorCombo_->setCurrentIndex(0);
        }
    } catch (const std::exception& error) {
        doctors_.clear();
        QSignalBlocker blocker(doctorCombo_);
        doctorCombo_->clear();
        showError(error);
    }

    loadSlots();
}

void MainWindow::loadSlots() {
    slots_.clear();
    slotsList_->clear();
    bookButton_->setEnabled(false);

    const std::optional<Doctor> doctor = selectedDoctor();
    if (!doctor) {
        slotsHintLabel_->setText("Выберите врача");
        slotsHintLabel_->show();
        return;
    }

    try {
        slots_ = appointmentsService_.availableSlots(doctor->id(), dayStart(dateEdit_->date()));
        for (const TimeSlot& slot : slots_) {
            slotsList_->addItem(slotTime(slot));
        }

        bookButton_->setEnabled(!slots_.empty());
        if (slots_.empty()) {
            slotsHintLabel_->setText("На выбранную дату свободных слотов нет");
            slotsHintLabel_->show();
        } else {
            slotsHintLabel_->hide();
            slotsList_->setCurrentRow(0);
        }
    } catch (const std::exception& error) {
        slotsHintLabel_->setText("Не удалось загрузить свободное время");
        slotsHintLabel_->show();
        showError(error);
    }
}

void MainWindow::bookSelectedSlot() {
    if (!patient_) {
        showLoginPage();
        return;
    }

    const std::optional<Doctor> doctor = selectedDoctor();
    const int row = slotsList_->currentRow();
    if (!doctor || row < 0 || row >= static_cast<int>(slots_.size())) {
        QMessageBox::information(this, "Запись на приём", "Выберите свободное время.");
        return;
    }

    try {
        const Appointment appointment = appointmentsService_.bookAppointment(
            patient_->id(), doctor->id(), slots_[static_cast<std::size_t>(row)]);
        QMessageBox::information(
            this,
            "Запись создана",
            QString("Вы записаны на %1 к врачу %2.")
                .arg(QString::fromStdString(TimeSlot::format(appointment.slot().start())))
                .arg(QString::fromStdString(doctor->fullName())));
        loadSlots();
        refreshAppointments();
        tabs_->setCurrentIndex(1);
    } catch (const std::exception& error) {
        showError(error);
        loadSlots();
    }
}

void MainWindow::refreshAppointments() {
    appointmentsTable_->setRowCount(0);
    if (!patient_) {
        return;
    }

    try {
        const std::vector<AppointmentInfo> appointments =
            appointmentsService_.listPatientAppointments(patient_->id());
        for (const AppointmentInfo& info : appointments) {
            const int row = appointmentsTable_->rowCount();
            appointmentsTable_->insertRow(row);

            auto* when = new QTableWidgetItem(appointmentTime(info.appointment.slot()));
            when->setData(Qt::UserRole,
                          QVariant::fromValue<qlonglong>(info.appointment.id()));
            appointmentsTable_->setItem(row, 0, when);
            appointmentsTable_->setItem(
                row, 1, new QTableWidgetItem(QString::fromStdString(info.doctor.fullName())));
            appointmentsTable_->setItem(
                row,
                2,
                new QTableWidgetItem(QString::fromStdString(info.doctor.specialization())));
            appointmentsTable_->setItem(
                row, 3, new QTableWidgetItem(QString::fromStdString(info.doctor.room())));
            appointmentsTable_->setItem(
                row, 4, new QTableWidgetItem(statusText(info.appointment.status())));
        }

        appointmentsTable_->resizeColumnsToContents();
        appointmentsTable_->horizontalHeader()->setStretchLastSection(true);
    } catch (const std::exception& error) {
        showError(error);
    }
}

void MainWindow::cancelSelectedAppointment() {
    if (!patient_) {
        return;
    }

    const int row = appointmentsTable_->currentRow();
    if (row < 0) {
        QMessageBox::information(this, "Отмена записи", "Выберите запись в таблице.");
        return;
    }

    QTableWidgetItem* when = appointmentsTable_->item(row, 0);
    if (!when) {
        return;
    }
    const long long appointmentId = when->data(Qt::UserRole).toLongLong();
    const QString doctorName =
        appointmentsTable_->item(row, 1) ? appointmentsTable_->item(row, 1)->text() : QString();

    const QMessageBox::StandardButton answer = QMessageBox::question(
        this,
        "Отмена записи",
        QString("Отменить приём к врачу %1?").arg(doctorName),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);
    if (answer != QMessageBox::Yes) {
        return;
    }

    try {
        appointmentsService_.cancelAppointment(appointmentId, patient_->id());
        refreshAppointments();
        loadSlots();
    } catch (const std::exception& error) {
        showError(error);
    }
}

void MainWindow::editProfile() {
    if (!patient_) {
        return;
    }

    ProfileDialog dialog(patients_, *patient_, this);
    if (dialog.exec() != QDialog::Accepted) {
        return;
    }

    const std::optional<Patient> updated = dialog.updatedPatient();
    if (updated) {
        patient_ = *updated;
        refreshPatientHeader();
        refreshProfile();
    }
}

void MainWindow::deleteAccount() {
    if (!patient_) {
        return;
    }

    const QMessageBox::StandardButton answer = QMessageBox::question(
        this,
        "Удаление аккаунта",
        "Удалить профиль и все записи? Это действие необратимо.",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);
    if (answer != QMessageBox::Yes) {
        return;
    }

    try {
        patients_.deletePatient(patient_->id());
        QMessageBox::information(this, "Аккаунт удалён", "Профиль и записи удалены.");
        showLoginPage();
    } catch (const std::exception& error) {
        showError(error);
    }
}

void MainWindow::logout() {
    showLoginPage();
}

void MainWindow::showError(const std::exception& error) {
    QMessageBox::warning(this, "Ошибка", QString::fromStdString(error.what()));
}

std::optional<Doctor> MainWindow::selectedDoctor() const {
    const QVariant data = doctorCombo_->currentData();
    if (!data.isValid()) {
        return std::nullopt;
    }

    const int index = data.toInt();
    if (index < 0 || index >= static_cast<int>(doctors_.size())) {
        return std::nullopt;
    }
    return doctors_[static_cast<std::size_t>(index)];
}

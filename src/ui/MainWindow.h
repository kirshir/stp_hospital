#pragma once

#include <optional>
#include <vector>

#include <QMainWindow>

#include "domain/Doctor.h"
#include "domain/Patient.h"
#include "domain/TimeSlot.h"

class QComboBox;
class QDateEdit;
class QLabel;
class QLineEdit;
class QListWidget;
class QPushButton;
class QStackedWidget;
class QTableWidget;
class QTabWidget;
class AppointmentService;
class DoctorService;
class PatientService;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(PatientService& patients,
               DoctorService& doctors,
               AppointmentService& appointments,
               QWidget* parent = nullptr);

private:
    void setupUi();
    QWidget* createLoginPage();
    QWidget* createMainPage();
    QWidget* createProfileTab();
    QWidget* createBookingTab();
    QWidget* createAppointmentsTab();

    void attemptLogin();
    void openRegistration();
    void showMainPage();
    void showLoginPage();
    void refreshPatientHeader();
    void refreshProfile();

    void loadSpecializations();
    void loadDoctors();
    void loadSlots();
    void bookSelectedSlot();

    void refreshAppointments();
    void cancelSelectedAppointment();

    void editProfile();
    void deleteAccount();
    void logout();
    void showError(const std::exception& error);

    std::optional<Doctor> selectedDoctor() const;

    PatientService& patients_;
    DoctorService& doctorsService_;
    AppointmentService& appointmentsService_;

    std::optional<Patient> patient_;
    std::vector<Doctor> doctors_;
    std::vector<TimeSlot> slots_;

    QStackedWidget* pages_ = nullptr;
    QWidget* loginPage_ = nullptr;
    QWidget* mainPage_ = nullptr;
    QLineEdit* loginPhoneEdit_ = nullptr;
    QLabel* patientLabel_ = nullptr;
    QTabWidget* tabs_ = nullptr;

    QLabel* profileNameLabel_ = nullptr;
    QLabel* profilePhoneLabel_ = nullptr;
    QLabel* profileEmailLabel_ = nullptr;

    QComboBox* specializationCombo_ = nullptr;
    QComboBox* doctorCombo_ = nullptr;
    QDateEdit* dateEdit_ = nullptr;
    QListWidget* slotsList_ = nullptr;
    QPushButton* bookButton_ = nullptr;
    QLabel* slotsHintLabel_ = nullptr;

    QTableWidget* appointmentsTable_ = nullptr;
};

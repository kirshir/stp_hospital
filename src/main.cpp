#include <QApplication>
#include <QMessageBox>

#include "config/Config.h"
#include "repository/postgres/PgAppointmentRepository.h"
#include "repository/postgres/PgDatabase.h"
#include "repository/postgres/PgDoctorRepository.h"
#include "repository/postgres/PgPatientRepository.h"
#include "service/AppointmentService.h"
#include "service/DoctorService.h"
#include "service/PatientService.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);
    application.setApplicationName("Поликлиника");

    try {
        const Config config = Config::load();
        PgDatabase database(config);
        PgPatientRepository patientRepository(database);
        PgDoctorRepository doctorRepository(database);
        PgAppointmentRepository appointmentRepository(database);

        PatientService patientService(patientRepository);
        DoctorService doctorService(doctorRepository);
        AppointmentService appointmentService(
            patientRepository, doctorRepository, appointmentRepository);

        MainWindow window(patientService, doctorService, appointmentService);
        window.show();

        return application.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(nullptr, "Ошибка запуска", error.what());
        return 1;
    }
}

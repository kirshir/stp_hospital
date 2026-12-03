cmake_minimum_required(VERSION 3.16)

project(stp_hospital LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets)
find_package(PkgConfig REQUIRED)
pkg_check_modules(PQXX REQUIRED IMPORTED_TARGET libpqxx)

add_library(hospital_core STATIC
    src/config/Config.cpp
    src/domain/Appointment.cpp
    src/domain/AppointmentStatus.cpp
    src/domain/Doctor.cpp
    src/domain/Patient.cpp
    src/domain/TimeSlot.cpp
    src/repository/postgres/PgAppointmentRepository.cpp
    src/repository/postgres/PgDatabase.cpp
    src/repository/postgres/PgDoctorRepository.cpp
    src/repository/postgres/PgMapping.cpp
    src/repository/postgres/PgPatientRepository.cpp
    src/service/AppointmentService.cpp
    src/service/DoctorService.cpp
    src/service/PatientService.cpp
)

target_include_directories(hospital_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)
target_link_libraries(hospital_core PUBLIC PkgConfig::PQXX)
target_compile_options(hospital_core PRIVATE -Wall -Wextra -Wpedantic)

add_executable(stp_hospital
    src/main.cpp
    src/ui/MainWindow.cpp
    src/ui/ProfileDialog.cpp
    src/ui/RegisterDialog.cpp
)
target_link_libraries(stp_hospital PRIVATE hospital_core Qt5::Widgets)
target_compile_options(stp_hospital PRIVATE -Wall -Wextra -Wpedantic)

#include <iostream>

#include <QApplication>
#include <QLabel>
#include <QMessageBox>

#include "config/Config.h"
#include "repository/postgres/PgDatabase.h"

int main(int argc, char* argv[]) {
    QApplication application(argc, argv);

    try {
        const Config config = Config::load();
        PgDatabase database(config);
        std::cout << "Подключение к базе данных установлено" << std::endl;

        QLabel window("Поликлиника: подключение к базе данных установлено");
        window.resize(520, 120);
        window.setAlignment(Qt::AlignCenter);
        window.show();

        return application.exec();
    } catch (const std::exception& error) {
        QMessageBox::critical(nullptr, "Ошибка запуска", error.what());
        return 1;
    }
}

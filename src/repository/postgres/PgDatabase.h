#pragma once

#include <memory>
#include <string>

#include <pqxx/pqxx>

#include "common/AppException.h"
#include "config/Config.h"

class PgDatabase {
public:
    explicit PgDatabase(const Config& config);

    pqxx::connection& connection();

private:
    std::unique_ptr<pqxx::connection> connection_;
};

template <typename Fn>
auto withDatabaseErrors(Fn&& fn,
                        const std::string& uniqueMessage =
                            "Запись с такими данными уже существует") -> decltype(fn()) {
    try {
        return fn();
    } catch (const pqxx::unique_violation&) {
        throw ValidationError(uniqueMessage);
    } catch (const pqxx::sql_error& error) {
        throw RepositoryError(std::string("Ошибка запроса к базе данных: ") + error.what());
    } catch (const pqxx::failure& error) {
        throw RepositoryError(std::string("Ошибка работы с базой данных: ") + error.what());
    } catch (const AppError&) {
        throw;
    } catch (const std::exception& error) {
        throw RepositoryError(std::string("Ошибка базы данных: ") + error.what());
    }
}

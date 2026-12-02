#include "repository/postgres/PgDatabase.h"

PgDatabase::PgDatabase(const Config& config) {
    try {
        connection_ = std::make_unique<pqxx::connection>(config.connectionString());
    } catch (const std::exception& error) {
        throw RepositoryError(std::string("Не удалось подключиться к PostgreSQL: ") + error.what());
    }
}

pqxx::connection& PgDatabase::connection() {
    return *connection_;
}

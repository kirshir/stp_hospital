#pragma once

#include <string>

struct Config {
    std::string dbHost;
    int dbPort;
    std::string dbName;
    std::string dbUser;
    std::string dbPassword;

    static Config load();
    std::string connectionString() const;
};

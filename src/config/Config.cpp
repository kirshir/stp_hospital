#include "config/Config.h"

#include <cstdlib>
#include <fstream>
#include <map>
#include <sstream>
#include <string>

#include "common/AppException.h"

namespace {

std::string trim(const std::string& value) {
    const auto begin = value.find_first_not_of(" \t\r\n");
    if (begin == std::string::npos) {
        return "";
    }
    const auto end = value.find_last_not_of(" \t\r\n");
    return value.substr(begin, end - begin + 1);
}

std::map<std::string, std::string> readDotEnv() {
    std::map<std::string, std::string> values;
    std::ifstream file(".env");
    if (!file) {
        return values;
    }

    std::string line;
    while (std::getline(file, line)) {
        const auto comment = line.find('#');
        if (comment != std::string::npos) {
            line = line.substr(0, comment);
        }
        line = trim(line);
        if (line.empty()) {
            continue;
        }
        const auto separator = line.find('=');
        if (separator == std::string::npos) {
            continue;
        }
        const std::string key = trim(line.substr(0, separator));
        std::string value = trim(line.substr(separator + 1));
        if (value.size() >= 2 &&
            ((value.front() == '"' && value.back() == '"') ||
             (value.front() == '\'' && value.back() == '\''))) {
            value = value.substr(1, value.size() - 2);
        }
        values[key] = value;
    }
    return values;
}

std::string readValue(const std::map<std::string, std::string>& fileValues,
                      const std::string& key,
                      const std::string& fallback) {
    const char* environment = std::getenv(key.c_str());
    if (environment != nullptr && *environment != '\0') {
        return environment;
    }
    const auto it = fileValues.find(key);
    if (it != fileValues.end() && !it->second.empty()) {
        return it->second;
    }
    return fallback;
}

}

Config Config::load() {
    const auto fileValues = readDotEnv();

    Config config;
    config.dbHost = readValue(fileValues, "DB_HOST", "127.0.0.1");
    config.dbName = readValue(fileValues, "DB_NAME", "");
    config.dbUser = readValue(fileValues, "DB_USER", "");
    config.dbPassword = readValue(fileValues, "DB_PASSWORD", "");

    const std::string portValue = readValue(fileValues, "DB_PORT", "5432");
    try {
        config.dbPort = std::stoi(portValue);
    } catch (const std::exception&) {
        throw ConfigError("DB_PORT должен быть числом");
    }

    if (config.dbPort <= 0 || config.dbPort > 65535) {
        throw ConfigError("DB_PORT должен быть в диапазоне 1..65535");
    }
    if (config.dbName.empty()) {
        throw ConfigError("Не задан DB_NAME");
    }
    if (config.dbUser.empty()) {
        throw ConfigError("Не задан DB_USER");
    }
    if (config.dbPassword.empty()) {
        throw ConfigError("Не задан DB_PASSWORD");
    }

    return config;
}

std::string Config::connectionString() const {
    std::ostringstream stream;
    stream << "host=" << dbHost
           << " port=" << dbPort
           << " dbname=" << dbName
           << " user=" << dbUser
           << " password=" << dbPassword
           << " connect_timeout=5";
    return stream.str();
}

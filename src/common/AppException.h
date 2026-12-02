#pragma once

#include <stdexcept>
#include <string>

class AppError : public std::runtime_error {
public:
    explicit AppError(const std::string& message) : std::runtime_error(message) {}
};

class ConfigError : public AppError {
public:
    explicit ConfigError(const std::string& message) : AppError(message) {}
};

class RepositoryError : public AppError {
public:
    explicit RepositoryError(const std::string& message) : AppError(message) {}
};

class ValidationError : public AppError {
public:
    explicit ValidationError(const std::string& message) : AppError(message) {}
};

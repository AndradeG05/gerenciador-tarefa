#ifndef DOMAIN_ERROR_HPP
#define DOMAIN_ERROR_HPP

#include <stdexcept>
#include <string>

class domain_error : public std::runtime_error {
public:
    using std::runtime_error::runtime_error;
};

class invalid_task_error : public domain_error {
public:
    explicit invalid_task_error(const std::string& message)
        : domain_error{"tarefa invalida: " + message} {}
};

class invalid_member_error : public domain_error {
public:
    explicit invalid_member_error(const std::string& message)
        : domain_error{"membro invalido: " + message} {}
};

class task_not_found_error : public domain_error {
public:
    explicit task_not_found_error(int id)
        : domain_error{"tarefa nao encontrada: id " + std::to_string(id)} {}
};

class persistence_error : public domain_error {
public:
    explicit persistence_error(const std::string& message)
        : domain_error{"erro de persistencia: " + message} {}
};

#endif

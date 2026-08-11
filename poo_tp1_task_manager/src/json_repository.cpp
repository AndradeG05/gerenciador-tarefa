#include "json_repository.hpp"

#include "domain_error.hpp"
#include "serialization.hpp"

#include <exception>
#include <fstream>
#include <utility>

json_repository::json_repository(std::filesystem::path file_path)
    : file_path_(std::move(file_path)) {}

void json_repository::save(const project_state& state) {
    std::ofstream output{file_path_};
    if (!output) {
        throw persistence_error{"nao foi possivel abrir o arquivo para escrita"};
    }
    const nlohmann::json document = state;
    output << document.dump(2) << '\n';
    if (!output) {
        throw persistence_error{"falha durante a escrita do arquivo"};
    }
}

load_result json_repository::load() const {
    std::ifstream input{file_path_};
    if (!input) {
        return std::string{"arquivo de estado nao encontrado"};
    }

    try {
        nlohmann::json document;
        input >> document;
        return document.get<project_state>();
    } catch (const std::exception& error) {
        return std::string{"falha ao carregar JSON: "} + error.what();
    }
}

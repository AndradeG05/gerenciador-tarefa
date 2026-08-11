#ifndef JSON_REPOSITORY_HPP
#define JSON_REPOSITORY_HPP

#include "repository.hpp"

#include <filesystem>

class json_repository final : public repository {
private:
    std::filesystem::path file_path_;

public:
    explicit json_repository(std::filesystem::path file_path);

    void save(const project_state& state) override;
    load_result load() const override;
};

#endif

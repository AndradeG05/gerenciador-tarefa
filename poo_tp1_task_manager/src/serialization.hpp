#ifndef SERIALIZATION_HPP
#define SERIALIZATION_HPP

#include "state.hpp"

#include <nlohmann/json.hpp>

void to_json(nlohmann::json& json, const checklist_item_state& state);
void from_json(const nlohmann::json& json, checklist_item_state& state);
void to_json(nlohmann::json& json, const member_state& state);
void from_json(const nlohmann::json& json, member_state& state);
void to_json(nlohmann::json& json, const task_state& state);
void from_json(const nlohmann::json& json, task_state& state);
void to_json(nlohmann::json& json, const project_state& state);
void from_json(const nlohmann::json& json, project_state& state);

#endif

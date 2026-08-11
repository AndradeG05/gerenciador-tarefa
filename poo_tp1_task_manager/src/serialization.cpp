#include "serialization.hpp"

#include "domain_error.hpp"

using nlohmann::json;

void to_json(json& output, const checklist_item_state& state) {
    output = json{{"description", state.description}, {"done", state.done}};
}

void from_json(const json& input, checklist_item_state& state) {
    input.at("description").get_to(state.description);
    input.at("done").get_to(state.done);
}

void to_json(json& output, const member_state& state) {
    output = json{
        {"id", state.id},
        {"name", state.name},
        {"completed_tasks", state.completed_tasks}};
}

void from_json(const json& input, member_state& state) {
    input.at("id").get_to(state.id);
    input.at("name").get_to(state.name);
    input.at("completed_tasks").get_to(state.completed_tasks);
}

void to_json(json& output, const task_state& state) {
    output = json{
        {"type", state.type},
        {"id", state.id},
        {"title", state.title},
        {"estimated_hours", state.estimated_hours},
        {"finished", state.finished},
        {"checklist_items", state.checklist_items}};

    if (state.type == "development") {
        output["complexity"] = state.complexity;
        output["language"] = state.language;
        return;
    }
    if (state.type == "meeting") {
        output["participants"] = state.participants;
        output["duration_minutes"] = state.duration_minutes;
        return;
    }
    throw persistence_error{"tipo de tarefa desconhecido: " + state.type};
}

void from_json(const json& input, task_state& state) {
    input.at("type").get_to(state.type);
    input.at("id").get_to(state.id);
    input.at("title").get_to(state.title);
    input.at("estimated_hours").get_to(state.estimated_hours);
    input.at("finished").get_to(state.finished);
    input.at("checklist_items").get_to(state.checklist_items);

    if (state.type == "development") {
        input.at("complexity").get_to(state.complexity);
        input.at("language").get_to(state.language);
        return;
    }
    if (state.type == "meeting") {
        input.at("participants").get_to(state.participants);
        input.at("duration_minutes").get_to(state.duration_minutes);
        return;
    }
    throw persistence_error{"tipo de tarefa desconhecido: " + state.type};
}

void to_json(json& output, const project_state& state) {
    output = json{
        {"version", state.version},
        {"id", state.id},
        {"name", state.name},
        {"members", state.members},
        {"tasks", state.tasks}};
}

void from_json(const json& input, project_state& state) {
    input.at("version").get_to(state.version);
    if (state.version != current_state_version) {
        throw persistence_error{
            "versao nao suportada: " + std::to_string(state.version)};
    }
    input.at("id").get_to(state.id);
    input.at("name").get_to(state.name);
    input.at("members").get_to(state.members);
    input.at("tasks").get_to(state.tasks);
}

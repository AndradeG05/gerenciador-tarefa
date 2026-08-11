#include "app.hpp"
#include "json_repository.hpp"
#include "main_window.hpp"
#include "member.hpp"
#include "project.hpp"

#include <QApplication>

#include <memory>
#include <utility>

int main(int argc, char** argv) {
    QApplication qt{argc, argv};

    project model{101, "Sistema academico"};
    model.add_member(std::make_shared<member>(1, "Ana"));
    json_repository repository{"estado.json"};
    app core{std::move(model), repository};
    core.add_development_task(10, "Implementar TP3", 6, 4, "C++");
    core.add_meeting_task(11, "Revisar entrega", 1, 5, 60);
    main_window window{core};
    window.show();

    return qt.exec();
}

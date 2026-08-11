#include "main_window.hpp"

#include "domain_error.hpp"

#include <QComboBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QString>
#include <QVariant>
#include <QVBoxLayout>
#include <QWidget>

#include <exception>
#include <sstream>
#include <string>
#include <type_traits>
#include <variant>

main_window::main_window(app& core)
    : core_(core),
      task_list_(new QListWidget),
      id_input_(new QSpinBox),
      title_input_(new QLineEdit),
      hours_input_(new QSpinBox),
      type_input_(new QComboBox),
      first_parameter_input_(new QSpinBox),
      second_parameter_input_(new QSpinBox),
      language_input_(new QLineEdit) {
    setWindowTitle("Gerenciador de tarefas - TP3");
    resize(1000, 620);

    id_input_->setRange(1, 1000000);
    hours_input_->setRange(0, 100000);
    first_parameter_input_->setRange(1, 10000);
    second_parameter_input_->setRange(1, 100000);
    type_input_->addItem("Desenvolvimento");
    type_input_->addItem("Reuniao");
    language_input_->setText("C++");

    auto* form = new QFormLayout;
    form->addRow("ID", id_input_);
    form->addRow("Titulo", title_input_);
    form->addRow("Horas estimadas", hours_input_);
    form->addRow("Tipo", type_input_);
    form->addRow("Complexidade / participantes", first_parameter_input_);
    form->addRow("Duracao da reuniao", second_parameter_input_);
    form->addRow("Linguagem", language_input_);

    auto* add_button = new QPushButton("Adicionar");
    auto* remove_button = new QPushButton("Remover selecionada");
    auto* process_button = new QPushButton("Calcular prioridades");
    auto* save_button = new QPushButton("Salvar");
    auto* load_button = new QPushButton("Carregar");

    auto* actions = new QHBoxLayout;
    actions->addWidget(add_button);
    actions->addWidget(remove_button);
    actions->addWidget(process_button);
    actions->addWidget(save_button);
    actions->addWidget(load_button);

    auto* layout = new QVBoxLayout;
    layout->addWidget(new QLabel("Tarefas do projeto"));
    layout->addWidget(task_list_);
    layout->addLayout(form);
    layout->addLayout(actions);

    auto* central = new QWidget;
    central->setLayout(layout);
    setCentralWidget(central);

    connect(add_button, &QPushButton::clicked, this, [this] { add_task(); });
    connect(remove_button, &QPushButton::clicked, this, [this] {
        remove_selected_task();
    });
    connect(process_button, &QPushButton::clicked, this, [this] {
        process_tasks();
    });
    connect(save_button, &QPushButton::clicked, this, [this] { save_state(); });
    connect(load_button, &QPushButton::clicked, this, [this] { load_state(); });

    refresh_tasks();
}

void main_window::refresh_tasks() {
    task_list_->clear();
    for (const auto& item : core_.model().get_tasks()) {
        auto* row = new QListWidgetItem(QString::fromStdString(item->format_summary()));
        row->setData(Qt::UserRole, item->get_id());
        task_list_->addItem(row);
    }
}

void main_window::add_task() {
    try {
        const int id = id_input_->value();
        const std::string title = title_input_->text().toStdString();
        const int hours = hours_input_->value();
        if (type_input_->currentIndex() == 0) {
            core_.add_development_task(
                id,
                title,
                hours,
                first_parameter_input_->value(),
                language_input_->text().toStdString());
        } else {
            core_.add_meeting_task(
                id,
                title,
                hours,
                first_parameter_input_->value(),
                second_parameter_input_->value());
        }
        refresh_tasks();
    } catch (const std::exception& error) {
        show_error(QString::fromUtf8(error.what()));
    }
}

void main_window::remove_selected_task() {
    QListWidgetItem* selected = task_list_->currentItem();
    if (selected == nullptr) {
        show_error("Selecione uma tarefa para remover.");
        return;
    }
    try {
        core_.remove_task(selected->data(Qt::UserRole).toInt());
        refresh_tasks();
    } catch (const std::exception& error) {
        show_error(QString::fromUtf8(error.what()));
    }
}

void main_window::process_tasks() {
    try {
        const priority_result priorities = core_.process_priorities();
        std::ostringstream output;
        for (const auto& [id, priority] : priorities) {
            output << "Tarefa " << id << ": " << priority << '\n';
        }
        QMessageBox::information(
            this,
            "Prioridades",
            QString::fromStdString(output.str()));
    } catch (const std::exception& error) {
        show_error(QString::fromUtf8(error.what()));
    }
}

void main_window::save_state() {
    try {
        core_.save();
        QMessageBox::information(this, "Persistencia", "Estado salvo em JSON.");
    } catch (const std::exception& error) {
        show_error(QString::fromUtf8(error.what()));
    }
}

void main_window::load_state() {
    const load_result result = core_.load();
    std::visit(
        [this](const auto& value) {
            using value_type = std::decay_t<decltype(value)>;
            if constexpr (std::is_same_v<value_type, project_state>) {
                refresh_tasks();
                QMessageBox::information(
                    this, "Persistencia", "Estado restaurado do JSON.");
            } else {
                show_error(QString::fromStdString(value));
            }
        },
        result);
}

void main_window::show_error(const QString& message) {
    QMessageBox::warning(this, "Erro", message);
}

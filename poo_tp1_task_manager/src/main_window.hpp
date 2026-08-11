#ifndef MAIN_WINDOW_HPP
#define MAIN_WINDOW_HPP

#include "app.hpp"

#include <QMainWindow>

class QComboBox;
class QLineEdit;
class QListWidget;
class QSpinBox;

class main_window final : public QMainWindow {
private:
    app& core_;
    QListWidget* task_list_;
    QSpinBox* id_input_;
    QLineEdit* title_input_;
    QSpinBox* hours_input_;
    QComboBox* type_input_;
    QSpinBox* first_parameter_input_;
    QSpinBox* second_parameter_input_;
    QLineEdit* language_input_;

    void refresh_tasks();
    void add_task();
    void remove_selected_task();
    void process_tasks();
    void save_state();
    void load_state();
    void show_error(const QString& message);

public:
    explicit main_window(app& core);
};

#endif

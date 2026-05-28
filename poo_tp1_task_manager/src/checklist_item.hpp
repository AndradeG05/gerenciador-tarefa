#ifndef CHECKLIST_ITEM_HPP
#define CHECKLIST_ITEM_HPP

#include <string>

class ChecklistItem {
private:
    std::string description_;
    bool done_;

public:
    explicit ChecklistItem(std::string description);
    ~ChecklistItem();

    const std::string& get_description() const;
    bool get_done() const;

    bool is_valid() const;
    void mark_done();
    std::string format_status() const;
};

#endif

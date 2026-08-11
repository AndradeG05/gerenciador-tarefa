#ifndef CHECKLIST_ITEM_HPP
#define CHECKLIST_ITEM_HPP

#include <string>

class checklist_item {
private:
    std::string description_;
    bool done_;

public:
    explicit checklist_item(std::string description, bool done = false);
    ~checklist_item();

    const std::string& get_description() const;
    bool get_done() const;

    bool is_valid() const;
    void mark_done();
    std::string format_status() const;
};

#endif

#ifndef REPORTABLE_HPP
#define REPORTABLE_HPP

#include <string>

class reportable {
public:
    virtual std::string format_report() const = 0;
    virtual ~reportable() = default;
};

#endif

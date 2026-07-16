#ifndef REPORTABLE_HPP
#define REPORTABLE_HPP

#include <string>

class Reportable {
public:
    virtual std::string format_report() const = 0;
    virtual ~Reportable() = default;
};

#endif

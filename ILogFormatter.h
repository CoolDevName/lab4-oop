#pragma once
#include <string>
#include "LogEvent.h"

using namespace std;

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual string format(const LogEvent& event) const = 0;
};
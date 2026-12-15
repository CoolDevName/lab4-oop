#pragma once
#include <string>
#include <memory>
#include "LogEvent.h"
#include "ILogFormatter.h"

using namespace std;

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void setFormatter(shared_ptr<ILogFormatter> f) = 0;
};
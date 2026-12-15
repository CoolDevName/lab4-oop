#pragma once
#include "ILogger.h"
#include "Loggers.h"
#include "Formatters.h"

using namespace std;

class LoggingProxy : public ILogger {
private:
    unique_ptr<ILogger> currentLogger_;
    shared_ptr<ILogFormatter> formatter_;
public:
    LoggingProxy() : formatter_(make_shared<TextFormatter>()) {
        currentLogger_ = make_unique<ConsoleLogger>(formatter_);
    }

    void setFormatter(shared_ptr<ILogFormatter> f) override {
        formatter_ = move(f);
        if (currentLogger_) currentLogger_->setFormatter(formatter_);
    }

    void setFormatterFromString(const string& type) {
        setFormatter(createFormatter(type));
    }

    void setLoggerFromString(const string& type) {
        if (type == "console") {
            currentLogger_ = make_unique<ConsoleLogger>(formatter_);
        }
        else if (type == "null") {
            currentLogger_ = make_unique<NullLogger>();
        }
        else if (type.rfind("file ", 0) == 0) {
            string filename = type.substr(5);
            currentLogger_ = make_unique<FileLogger>(filename, formatter_);
        }
    }

    void log(const LogEvent& event) override {
        if (currentLogger_) currentLogger_->log(event);
    }
};
#pragma once
#include "ILogger.h"
#include <iostream>
#include <fstream>
#include <stdexcept>

class ConsoleLogger : public ILogger {
protected:
    shared_ptr<ILogFormatter> formatter_;
public:
    ConsoleLogger(shared_ptr<ILogFormatter> f) : formatter_(move(f)) {}

    void setFormatter(shared_ptr<ILogFormatter> f) override { formatter_ = move(f); }

    void log(const LogEvent& event) override {
        if (formatter_) cout << formatter_->format(event) << "\n";
    }
};

class FileLogger : public ILogger {
protected:
    shared_ptr<ILogFormatter> formatter_;
    ofstream file;
public:
    FileLogger(const string& filename, shared_ptr<ILogFormatter> f)
        : formatter_(move(f)), file(filename, ios::app) {
        if (!file.is_open())
            throw runtime_error("Не удалось открыть файл: " + filename);
    }

    ~FileLogger() override {
        if (file.is_open()) file.close();
    }

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void setFormatter(shared_ptr<ILogFormatter> f) override { formatter_ = move(f); }

    void log(const LogEvent& event) override {
        if (formatter_ && file.is_open()) {
            file << formatter_->format(event) << "\n";
            file.flush();
        }
    }
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent&) override {}
    void setFormatter(shared_ptr<ILogFormatter>) override {}
};

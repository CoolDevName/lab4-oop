#pragma once
#include "ILogFormatter.h"
#include <memory>
#include <string>

using namespace std;

class TextFormatter : public ILogFormatter {
public:
    string format(const LogEvent& e) const override;
};

class JsonFormatter : public ILogFormatter {
public:
    string format(const LogEvent& e) const override;
private:
    string escape(const string& s) const;
};

class CsvFormatter : public ILogFormatter {
public:
    string format(const LogEvent& e) const override;
private:
    string clean(const string& s) const;
};

shared_ptr<ILogFormatter> createFormatter(const string& type);
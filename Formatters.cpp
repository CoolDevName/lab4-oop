#include "Formatters.h"
#include <sstream>

string TextFormatter::format(const LogEvent& e) const {
    ostringstream oss;
    oss << "[" << e.timestamp << "] [" << e.level << "] [" << e.source << "] " << e.message;
    return oss.str();
}

string JsonFormatter::escape(const string& s) const {
    string res;
    for (char c : s) {
        if (c == '"' || c == '\\') res += '\\';
        res += c;
    }
    return res;
}

string JsonFormatter::format(const LogEvent& e) const {
    ostringstream oss;
    oss << "{\"timestamp\": \"" << escape(e.timestamp)
        << "\", \"level\": \"" << escape(e.level)
        << "\", \"source\": \"" << escape(e.source)
        << "\", \"message\": \"" << escape(e.message) << "\"}";
    return oss.str();
}

string CsvFormatter::clean(const string& s) const {
    string res = s;
    for (char& c : res) {
        if (c == ';' || c == '\n' || c == '\r') c = ' ';
    }
    return res;
}

string CsvFormatter::format(const LogEvent& e) const {
    return clean(e.timestamp) + ";" + clean(e.level) + ";" + clean(e.source) + ";" + clean(e.message);
}

shared_ptr<ILogFormatter> createFormatter(const string& type) {
    if (type == "json") return make_shared<JsonFormatter>();
    if (type == "csv")  return make_shared<CsvFormatter>();
    return make_shared<TextFormatter>();
}
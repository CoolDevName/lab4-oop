#pragma once
#include <string>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

using namespace std;

struct LogEvent {
    string timestamp;
    string level;
    string source;
    string message;

    LogEvent(string lvl, string src, string msg, string ts = "")
        : level(move(lvl)), source(move(src)), message(move(msg)) {
        timestamp = ts.empty() ? getCurrentTimestamp() : move(ts);
    }

    static string getCurrentTimestamp() {
        auto now = chrono::system_clock::now();
        time_t t = chrono::system_clock::to_time_t(now);
        tm local_tm = *localtime(&t);
        ostringstream oss;
        oss << put_time(&local_tm, "%Y-%m-%d %H:%M:%S");
        return oss.str();
    }
};

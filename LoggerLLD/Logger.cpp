#include <iostream>
#include <bits/stdc++.h>
using namespace std;

class LogLevel {
    string name;
    int value;

public:
    LogLevel() {}
    LogLevel(const string& name, int value) : name(name), value(value) {}

    int getValue() const {
        return this->value;
    }

    string getName() const {
        return this->name;
    }
};

class LogRegistry {
    unordered_map<string, LogLevel> LogLevels;

public:
    LogRegistry() {
        registerLogLevel("DEBUG", 10);
        registerLogLevel("INFO", 20);
        registerLogLevel("WARNING", 30);
        registerLogLevel("ERROR", 40);
        registerLogLevel("FATAL", 50);
    }

    void registerLogLevel(const string& name, int value) {
        this->LogLevels[name] = LogLevel(name, value);
    }

    LogLevel getLevel(const string& name) {
        return LogLevels[name];
    }
};

class Log {
public:
    string message;
    string time;
    LogLevel level;

    Log(const string& message, const string& time, const LogLevel& level)
        : message(message), time(time), level(level) {}
};

class OutputHandler {
public:
    virtual void emit(const Log& log) = 0;
    virtual ~OutputHandler() = default;
};

class ConsoleOutput : public OutputHandler {
public:
    void emit(const Log& log) override {
        cout << log.time << " [" << log.level.getName() << "] " << log.message << '\n';
    }
};

class FileOutput : public OutputHandler {
    ofstream outFile;

public:
    FileOutput(const string& fileName) {
        outFile.open(fileName, ios::app);
    }

    void emit(const Log& log) override {
        outFile << log.time << " [" << log.level.getName() << "] " << log.message << '\n';
    }

    ~FileOutput() {
        if (outFile.is_open())
            outFile.close();
    }
};

class Logger {
    int minLevel;
    LogRegistry registry;
    vector<OutputHandler*> handlers;

public:
    Logger() {
        minLevel = 20;
        registry = LogRegistry();
        handlers.push_back(new ConsoleOutput());
    }

    void addNewLogLevel(const string& name, int value) {
        registry.registerLogLevel(name, value);
    }

    void updateMinLevel(int value) {
        this->minLevel = value;
    }

    void addHandler(OutputHandler* handler) {
        handlers.push_back(handler);
    }

    void log(const string& levelName, const string& message) {
        LogLevel level = registry.getLevel(levelName);
        if (level.getValue() < minLevel)
            return;

        Log record(message, "TIME_NOW", level);
        for (auto& handler : handlers) {
            handler->emit(record);
        }
    }
    ~Logger(){
        delete[] handlers ;
    }
};

int main() {
    Logger logger;
    logger.addHandler(new FileOutput("app.log"));

    logger.log("INFO", "Application started");
    logger.log("DEBUG", "Debugging the system");
    logger.log("ERROR", "Something went wrong!");

    logger.addNewLogLevel("TRACE", 60);
    logger.log("TRACE", "Tracing system...");

    return 0;
}

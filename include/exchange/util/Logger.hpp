#pragma once
#include <iostream>
#include <string_view>

namespace exchange::util {

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void info(std::string_view msg) = 0;
};

class ConsoleLogger : public ILogger {
public:
    void info(std::string_view msg) override {
        std::cout << msg << "\n";
    }
};

class NullLogger : public ILogger {
public:
    void info(std::string_view) override {}
};

class GlobalLogger {
public:
    static ILogger& get() {
        if (!instance) {
            static ConsoleLogger default_logger;
            return default_logger;
        }
        return *instance;
    }
    
    static void set(ILogger* logger) {
        instance = logger;
    }

private:
    static ILogger* instance;
};

inline ILogger* GlobalLogger::instance = nullptr;

} // namespace exchange::util

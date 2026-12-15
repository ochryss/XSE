#include "Logger.h"
#include <iostream>

namespace xse {
    Logger::Level Logger::level = Logger::Level::Trace;

    void Logger::Initialize() {
        Logger::level = Logger::Level::Trace;
    }

    void Logger::Terminate() {

    }

    void Logger::Log(Level level, const char *prefix, const char *message) {
        if (Logger::level <= level) {
            std::cout << LevelToString(level) << ": ";
            std::cout << prefix << ": ";
            std::cout << message << std::endl;
        }
    }

    void Logger::Log(Level level, const char *message) {
        if (Logger::level <= level) {
            std::cout << LevelToString(level) << ": ";
            std::cout << message << std::endl;
        }
    }

    void Logger::SetLevel(Logger::Level level) {
        Logger::level = level;
    }

    Logger::Level Logger::GetLevel() {
        return Logger::level;
    }
}
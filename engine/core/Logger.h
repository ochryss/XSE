#pragma once
#include <cstdint>

namespace xse {
    class Logger {
        public:
            enum class Level : uint8_t {
                Trace = 0, Info, Warn, Error
            };

            static const char* LevelToString(Level level) {
                switch (level) {
                    case Level::Trace: return "Trace";
                    case Level::Info: return "Info";
                    case Level::Warn: return "Warning";
                    case Level::Error: return "Error";
                } return "";
            }

        private:
            static Level level;
        
        public:
            static void Initialize();
            static void Terminate();

            static void Log(Level level, const char* prefix, const char* message);
            static void Log(Level level, const char* message);

            static void SetLevel(Level level);
            static Level GetLevel();
    };
}
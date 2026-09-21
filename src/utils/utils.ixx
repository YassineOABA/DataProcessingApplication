module;

#include <algorithm>
#include <cctype>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

// Shared helper utilities used across the application.
// These types provide string sanitization, configuration handling, and logging
// without depending on a specific data-processing domain implementation.
export module utils;

// Utility functions for common string transformations used in CSV parsing and
// data normalization.
export class StringUtility {
public:
    static std::string trim(const std::string& input) {
        std::string result = input;
        const auto begin = result.find_first_not_of(" \t\r\n");
        if (begin == std::string::npos) {
            return "";
        }
        const auto end = result.find_last_not_of(" \t\r\n");
        return result.substr(begin, end - begin + 1);
    }

    static std::vector<std::string> split(const std::string& input, char delimiter) {
        std::vector<std::string> tokens;
        std::stringstream stream(input);
        std::string token;
        while (std::getline(stream, token, delimiter)) {
            tokens.push_back(token);
        }
        return tokens;
    }

    static std::string toLower(const std::string& input) {
        std::string result = input;
        std::transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
            return static_cast<char>(std::tolower(ch));
        });
        return result;
    }

    static std::string toUpper(const std::string& input) {
        std::string result = input;
        std::transform(result.begin(), result.end(), result.begin(), [](unsigned char ch) {
            return static_cast<char>(std::toupper(ch));
        });
        return result;
    }
};

// Lightweight configuration container for pipeline options and runtime settings.
export class ConfigManager {
public:
    explicit ConfigManager(std::unordered_map<std::string, std::string> values = {})
        : values_(std::move(values)) {}

    void setOption(const std::string& key, const std::string& value) {
        values_[key] = value;
    }

    std::string getOption(const std::string& key, const std::string& fallback = "") const {
        const auto it = values_.find(key);
        return it == values_.end() ? fallback : it->second;
    }

private:
    std::unordered_map<std::string, std::string> values_;
};

// Centralized console logging for informational, warning, and error messages.
export class Logger {
public:
    static void logInfo(const std::string& message) {
        std::cout << "[INFO] " << message << std::endl;
    }

    static void logWarning(const std::string& message) {
        std::cout << "[WARNING] " << message << std::endl;
    }

    static void logError(const std::string& message) {
        std::cerr << "[ERROR] " << message << std::endl;
    }
};

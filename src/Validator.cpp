#include "Validator.hpp"
#include <algorithm>
#include <cctype>
#include <regex>

bool Validator::isValidId(const std::string& idStr, int& outId) {
    if (idStr.empty()) return false;
    if (!std::all_of(idStr.begin(), idStr.end(), [](unsigned char c) { return std::isdigit(c); })) {
        return false;
    }
    try {
        long val = std::stol(idStr);
        if (val <= 0 || val > 2147483647L) return false;
        outId = static_cast<int>(val);
        return true;
    } catch (...) {
        return false;
    }
}

bool Validator::isNonEmpty(const std::string& value) {
    return std::any_of(value.begin(), value.end(), [](unsigned char c) { return !std::isspace(c); });
}

bool Validator::isValidEmail(const std::string& email) {
    static const std::regex pattern(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
    return std::regex_match(email, pattern);
}

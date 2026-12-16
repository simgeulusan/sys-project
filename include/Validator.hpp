#pragma once
#include <string>

class Validator {
public:
    static bool isValidId(const std::string& idStr, int& outId);
    static bool isNonEmpty(const std::string& value);
    static bool isValidEmail(const std::string& email);
};

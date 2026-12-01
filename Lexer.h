#pragma once

#include <cstdint>
#include <iostream>
#include <limits>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>

class read {
public:
    void decide(const std::string& line)
    {
        std::istringstream input(line);
        std::string command;
        if (!(input >> command)) return;

        std::string name;
        if (!(input >> name))
            throw std::runtime_error("Expected a variable name");

        if (command == "int" || command == "str") {
            std::string equals;
            if (!(input >> equals) || equals != "=")
                throw std::runtime_error("Expected '=' after " + name);

            if (command == "int") {
                std::int32_t value;
                if (!(input >> value))
                    throw std::runtime_error("Invalid 32-bit integer");
                requireEnd(input);
                num.emplace(name, value);
            } else {
                std::string word, value;
                while (input >> word) {
                    if (!value.empty()) value += ' ';
                    value += word;
                }
                str.emplace(name, value);
            }
        } else if (command == "print") {
            requireEnd(input);
            const auto integer = num.find(name);
            const auto stringValue = str.find(name);
            if (integer != num.end())
                std::cout << integer->second << '\n';
            else if (stringValue != str.end())
                std::cout << stringValue->second << '\n';
            else
                throw std::runtime_error("Undefined variable: " + name);
        } else {
            if (command != "add" && command != "subtract" &&
                command != "multiply" && command != "divide")
                throw std::runtime_error("Unknown command: " + command);

            std::string second;
            if (!(input >> second))
                throw std::runtime_error("Expected two integer variables");
            requireEnd(input);
            const std::int64_t left = integerValue(name);
            const std::int64_t right = integerValue(second);
            std::int64_t result;
            if (command == "add") result = left + right;
            else if (command == "subtract") result = left - right;
            else if (command == "multiply") result = left * right;
            else {
                if (right == 0) throw std::runtime_error("Division by zero");
                result = left / right;
            }
            if (result < std::numeric_limits<std::int32_t>::min() ||
                result > std::numeric_limits<std::int32_t>::max())
                throw std::runtime_error("32-bit integer overflow");
            std::cout << result << '\n';
        }
    }

private:
    static void requireEnd(std::istringstream& input)
    {
        std::string extra;
        if (input >> extra)
            throw std::runtime_error("Unexpected text: " + extra);
    }

    std::int32_t integerValue(const std::string& name) const
    {
        const auto value = num.find(name);
        if (value == num.end())
            throw std::runtime_error("Expected an integer variable: " + name);
        return value->second;
    }

    std::map<std::string, std::string> str;
    std::map<std::string, std::int32_t> num;
};

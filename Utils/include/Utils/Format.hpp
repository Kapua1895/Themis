#pragma once
#include <iostream>
#include <string>
#include <string_view>

namespace Utils {
    enum class Color {
        Reset,
        Red,
        BrightRed,
        Green,
        BrightGreen,
        Yellow,
        BrightYellow,
        Blue,
        Cyan
    };

    constexpr std::string_view GetAnsiCode(Color color) {
        switch (color) {
        case Color::Red:          return "\033[31m";
        case Color::BrightRed:    return "\033[91m";
        case Color::Green:        return "\033[32m";
        case Color::BrightGreen:  return "\033[92m";
        case Color::Yellow:       return "\033[33m";
        case Color::BrightYellow: return "\033[38;5;228m";
        case Color::Blue:         return "\033[34m";
        case Color::Cyan:         return "\033[36m";
        case Color::Reset:
        default:                  return "\033[0m";
        }
    }


    inline std::string Colorize(std::string_view text, Color color) {
        std::string result;
        result.reserve(text.size() + 10);
        result.append(GetAnsiCode(color));
        result.append(text);
        result.append(GetAnsiCode(Color::Reset));
        return result;
    }

    inline std::string InfoStr(std::string_view text) { return Colorize(text, Color::Cyan); }
    inline std::string SuccessStr(std::string_view text) { return Colorize(text, Color::BrightGreen); }
    inline std::string WarnStr(std::string_view text) { return Colorize(text, Color::BrightYellow); }
    inline std::string ErrorStr(std::string_view text) { return Colorize(text, Color::BrightRed); }


    inline void Print(std::string_view message, Color color = Color::Reset, std::ostream& stream = std::cout) {
        stream << Colorize(message, color) << '\n';
    }

    inline void Info(std::string_view message) { Print(std::string("[INFO] : ") += message, Color::Reset, std::cout); }
    inline void Success(std::string_view message) { Print(std::string("[SUCCESS] : ") += message, Color::BrightGreen, std::cout); }
    inline void Warn(std::string_view message) { Print(std::string("[WARNING] : ") += message, Color::BrightYellow, std::cerr); }
    inline void Error(std::string_view message) { Print(std::string("[ERROR] : ") += message, Color::BrightRed, std::cerr); }
}

#pragma once

#include <variant>

namespace ps::Compiler::parser::nodes::types {
    enum class EPrimitive {
        BYTE8,
        POSITIVE_BYTE8,
        SHORT16,
        POSITIVE_SHORT16,
        INTEGER32,
        POSITIVE_INTEGER32,
        LONG64,
        POSITIVE_LONG64,
        BOOL8,
        DOUBLE64,
        EMPTY0
    };

    using AType = std::variant<
        EPrimitive
    >;

    inline bool isNumber(const AType type) {
        if (std::holds_alternative<EPrimitive>(type)) {}
            switch (std::get<EPrimitive>(type)) {
                case EPrimitive::BYTE8:
                case EPrimitive::POSITIVE_BYTE8:
                case EPrimitive::SHORT16:
                case EPrimitive::POSITIVE_SHORT16:
                case EPrimitive::INTEGER32:
                case EPrimitive::POSITIVE_INTEGER32:
                case EPrimitive::LONG64:
                case EPrimitive::POSITIVE_LONG64:
                    return true;
                default: return false;
            }

        return false;
    }
}

#include "FToString.hpp"

namespace ps::Compiler::frontend {
    std::string toString(parser::nodes::types::AType from) {
        if (std::holds_alternative<parser::nodes::types::EPrimitive>(from)) {
            switch (std::get<parser::nodes::types::EPrimitive>(from)) {
                case parser::nodes::types::EPrimitive::INTEGER32:
                    return "Int32";
                case parser::nodes::types::EPrimitive::EMPTY0:
                    return "Empty0";
                case parser::nodes::types::EPrimitive::BYTE8:
                    return "Byte8";
                default: break;
            }
        }


        return "type";
    }
}
#include "FParseOther.hpp"

#include <map>

namespace ps::Compiler::parser::process::other {
    nodes::types::AType type(Cursor& cursor) {
        static std::map<std::string, nodes::types::EPrimitive> primitive_types = {
            { "Int32", nodes::types::EPrimitive::INTEGER32 },
            { "Byte8", nodes::types::EPrimitive::BYTE8 }
        };

        if (cursor.match(lexer::tokens::EType::LIT_IDENTIFIER)) {
            const auto typ = std::get<std::string>(cursor.getValue());
            cursor.next();
            return primitive_types.at(typ);
        }

        return nodes::types::EPrimitive::EMPTY0;
    }
}

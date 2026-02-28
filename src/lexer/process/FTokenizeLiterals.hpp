#pragma once

#include <string>

#include "../Cursor.hpp"

namespace ps::Compiler::lexer::tokenize_literals {
    std::string tokenizeIdentifier(Cursor& cursor);
    std::string tokenizeText(Cursor& cursor);
    std::string collectNumber(Cursor& cursor);
}

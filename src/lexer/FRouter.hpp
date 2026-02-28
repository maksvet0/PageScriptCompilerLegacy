#pragma once

#include <map>
#include <vector>
#include "Cursor.hpp"
#include "tokens/DToken.hpp"
#include "src/utils/Shortcuts.hpp"

namespace ps::Compiler::lexer {
    _PR_TOKENS tokenize(const std::string &text);
    inline _PR_SIZE size_of_text;

    tokens::DToken tokenizeLiteral(Cursor& cursor);
    namespace _ {
        inline std::map<char, tokens::EType> key_symbols = {
            { '(', tokens::EType::KS_LEFT_ROUND_BRACKET },
            { ')', tokens::EType::KS_RIGHT_ROUND_BRACKET },
            { ':', tokens::EType::KS_COLON },
            { '^', tokens::EType::KS_POWER },
            { '$', tokens::EType::KS_DOLLAR },
            { '=', tokens::EType::KS_EQUAL },
        };
        inline std::map<std::string, tokens::EType> keywords = {
            { "pub", tokens::EType::KW_PUBLIC },
            { "prv", tokens::EType::KW_PRIVATE },
            { "fam", tokens::EType::KW_FAMILY },
            { "ret", tokens::EType::KW_RETURN },
            { "del", tokens::EType::KW_DELETE }
        };
    }
}

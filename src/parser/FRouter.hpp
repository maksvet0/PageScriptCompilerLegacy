#pragma once

#include "Cursor.hpp"
#include "nodes/DMNodes.hpp"
#include "src/utils/Shortcuts.hpp"

namespace ps::Compiler::parser {
    inline _PR_SIZE _size_of_tokens;

    _PR_NODES parse(_PR_TOKENS from);
    nodes::ANode parseUnknown(Cursor& cursor);

    namespace _ {
        bool checkFunctionDefine(Cursor& cursor);
        bool checkVariable(Cursor& cursor);
    }
}

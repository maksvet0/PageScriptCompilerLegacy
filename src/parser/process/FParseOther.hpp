#pragma once

#include "src/parser/Cursor.hpp"
#include "src/parser/nodes/DMNodes.hpp"

namespace ps::Compiler::parser::process::other {
    nodes::types::AType type(Cursor& cursor);
}

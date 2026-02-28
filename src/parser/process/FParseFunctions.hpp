#pragma once

#include "src/parser/nodes/DMNodes.hpp"
#include "src/parser/Cursor.hpp"

namespace ps::Compiler::parser::process::functions {
    nodes::DFunctionDefine define(Cursor& cursor);
    std::vector<nodes::DFunctionArgument> arguments(Cursor& cursor);
}

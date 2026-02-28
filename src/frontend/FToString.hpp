#pragma once

#include <string>

#include "src/parser/nodes/DMNodes.hpp"

namespace ps::Compiler::frontend {
    [[nodiscard]] std::string toString(parser::nodes::types::AType from);
}

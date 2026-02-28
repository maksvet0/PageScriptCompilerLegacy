#pragma once

#include "src/lexer/tokens/EType.hpp"
#include "src/parser/nodes/EMModifiers.hpp"

namespace ps::Compiler::parser::process::modifiers {
    nodes::modifiers::EPrivacy privacy(lexer::tokens::EType from);
    nodes::modifiers::EEditable editable(lexer::tokens::EType from);
}

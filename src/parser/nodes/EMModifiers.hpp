#pragma once

namespace ps::Compiler::parser::nodes::modifiers {
    enum class EEditable {
        EDITABLE,
        CONST,
        CONSTEXPR
    };

    enum class EPrivacy {
        PUBLIC,
        PRIVATE,
        FAMILY
    };
}
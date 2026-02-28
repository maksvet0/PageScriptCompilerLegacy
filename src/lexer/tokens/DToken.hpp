#pragma once

#include "DValue.hpp"
#include "EType.hpp"

namespace ps::Compiler::lexer::tokens {
    struct DToken final {
        const EType type;
        const DValue value;
    };
}

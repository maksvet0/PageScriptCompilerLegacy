#pragma once

#include <string>
#include <variant>

namespace ps::Compiler::lexer::tokens {
    /*
     * DTokenValue is a value field of DToken structure
     */
    using DValue = std::variant<
        std::string,
        long long,
        long double
    >;
}

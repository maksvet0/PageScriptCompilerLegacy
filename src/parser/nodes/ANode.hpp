#pragma once

#include <string>
#include <variant>

namespace ps::Compiler::parser::nodes {
    struct DBinaryOperation;
    struct DVariable;
    struct DFunctionDefine;
    struct DString;
    struct DReturn;
    struct DDelete;
    using ANode = std::variant<
        DString,
        long long,
        long double,
        DFunctionDefine,
        DVariable,
        DBinaryOperation,
        DReturn,
        DDelete
    >;
    namespace indicators {
        constexpr char STRING = 0;
        constexpr char NUMBER = 1;
        constexpr char DOUBLE = 2;
        constexpr char FUNCTION_DEFINE = 3;
        constexpr char VARIABLE = 4;
        constexpr char BINARY_OPERATION = 5;
        constexpr char RETURN = 6;
        constexpr char DELETE = 7;
    }
}

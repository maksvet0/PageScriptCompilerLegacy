#pragma once

#include <cstdint>
#include <string>
#include <variant>
#include <vector>

namespace ps::Compiler::code_generation::micro_asm {;
    using ERegister = unsigned short;
    struct DNumber {
        enum class ESize {
            BYTE8,
            SHORT16,
            INT32,
            LONG64
        };
        ESize size;
        long long value;
    };

    using DReceiver = std::variant<ERegister>;
    using DValue = std::variant<
        DReceiver,
        DNumber
    >;

    struct DFunctionDefine {
        std::string name;
        struct DMiniArgument {
            std::string name;
            std::string type;
        };
        std::vector<DMiniArgument> args;
        std::string return_type;
    };

    struct DMove {
        DReceiver receiver;
        DValue value;
    };

    enum class EZeroOperation {
        RETURN,
        SYSTEM_CALL
    };

    using AOperation = std::variant<EZeroOperation, DFunctionDefine, DMove>;

    namespace identifiers {
        constexpr char ZERO_OPERATION = 0;
        constexpr char FUNCTION_DEFINE = 1;
        constexpr char MOVE = 2;
    }
}

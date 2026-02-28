#pragma once

#include <functional>
#include <vector>
#include "src/code_generation/DMAsm.hpp"
#include "src/parser/nodes/DMTypes.hpp"

namespace ps::SystemInterface {
    struct DInfo {
        std::string name;
        unsigned char id;
        Compiler::code_generation::micro_asm::ERegister exit_code_register;
    };

    using InfoFunction = DInfo();
    using InitFunction = void(std::string);
    using ReturnRegisterFunction = Compiler::code_generation::micro_asm::DReceiver(Compiler::parser::nodes::types::AType);
    using ExitFunction = std::vector<Compiler::code_generation::micro_asm::AOperation>();

    struct Self {
        DInfo info;
        std::function<ExitFunction> exit;
        std::function<ReturnRegisterFunction> returnRegister;
    };
}

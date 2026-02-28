#pragma once

#include <vector>
#include "DMAsm.hpp"
#include "DMTypes.hpp"

namespace ps::SystemInterface {
    struct DInfo {
        std::string name;
        unsigned char id;
        Compiler::code_generation::micro_asm::ERegister exit_code_register;
    };
    extern "C" {
        DInfo info();
        void init(const std::string &encoder_name);
        Compiler::code_generation::micro_asm::DReceiver returnRegister(Compiler::parser::nodes::types::AType type);
        std::vector<Compiler::code_generation::micro_asm::AOperation> exit();
    }
}

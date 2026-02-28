#pragma once

#include <unordered_map>
#include <vector>
#include "DMAsm.hpp"
#include "DMTypes.hpp"

namespace ps::Encoder {
    struct DInfo {
        std::string name;
        unsigned char id;
        std::unordered_map<
            Compiler::code_generation::micro_asm::EZeroOperation,
            std::vector<unsigned char>
        > zero_operations;
    };

    struct DData {
        std::unordered_map<std::string, unsigned short> register_variables;
    };

    extern "C" {
        DInfo info();
        std::vector<unsigned char> move(Compiler::code_generation::micro_asm::DMove instruction);
        //std::vector<unsigned char> defineVariable(Compiler::parser::nodes::types::AType type);
    }
}

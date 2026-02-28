#pragma once

#include <functional>
#include <map>
#include <vector>
#include "src/code_generation/DMAsm.hpp"

namespace ps::Encoder {
    struct DInfo {
        std::string name;
        unsigned char id;
        std::unordered_map<
            Compiler::code_generation::micro_asm::EZeroOperation,
            std::vector<unsigned char>
        > zero_operations;
    };

    using InfoFunction = DInfo();
    using MoveFunction = std::vector<unsigned char>(Compiler::code_generation::micro_asm::DMove);

    struct Self {
        DInfo info;
        std::function<MoveFunction> move;
    };
}

#pragma once

#include "AEncoder.hpp"
#include "src/utils/Shortcuts.hpp"
#include "src/code_generation/DMAsm.hpp"
#include <vector>

namespace ps::Compiler::encoders_manager {
    Encoder::Self load(std::string path);
    std::vector<unsigned char> encode(Encoder::Self encoder, _PR_ASMS instructions);
    namespace _ {
        std::vector<unsigned char> encodeZeroOperation(
            Encoder::Self encoder,
            code_generation::micro_asm::EZeroOperation instruction
        );
    }
}

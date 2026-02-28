#include <vector>

#include "api/AEncoder.hpp"

/*
 * X86-64 register map
 * GENERAL (32 bit):
 * EBX - 0001
 * ECX - 0002
 * EDX - 0003
 * ESI - 0004
 * EDI - 0005
 * GENERAL (64 bit):
 * RBX - 0101
 * RCX - 0102
 * RDX - 0103
 * RSI - 0104
 * STACK:
 * EBP - 9006
 * ESP - 9007
 *
 */

#define EAX 0
#define RAX 100
#define RDI 105
#define BYTE(x) static_cast<unsigned char>(x)

namespace ps::Encoder {
    inline DData _data = DData {
        .register_variables = {}
    };
     extern "C" {
         DInfo info() {
            return DInfo {
                .name = "x86_64",
                .id = 0x01,
                .zero_operations = {
                    {
                        Compiler::code_generation::micro_asm::EZeroOperation::RETURN,
                        {
                            BYTE(0xCB) // ret
                        }
                    },
                    {
                        Compiler::code_generation::micro_asm::EZeroOperation::SYSTEM_CALL,
                        {
                            BYTE(0x0F),
                            BYTE(0x05)
                        }
                    }
                }
            };
         }

         void addLongToVector(std::vector<unsigned char>& target, int64_t value) {
             target.push_back(BYTE(value & 0xFF));
             target.push_back(BYTE((value >> 8) & 0xFF));
             target.push_back(BYTE((value >> 16) & 0xFF));
             target.push_back(BYTE((value >> 24) & 0xFF));
             target.push_back(BYTE((value >> 32) & 0xFF));
             target.push_back(BYTE((value >> 40) & 0xFF));
             target.push_back(BYTE((value >> 48) & 0xFF));
             target.push_back(BYTE((value >> 56) & 0xFF));
         }

        std::vector<unsigned char> move(Compiler::code_generation::micro_asm::DMove instruction) {
            std::vector<unsigned char> result;
            using namespace Compiler::code_generation;

            if (std::holds_alternative<micro_asm::ERegister>(instruction.receiver)
                && std::holds_alternative<micro_asm::DNumber>(instruction.value)) {
                switch (std::get<micro_asm::ERegister>(instruction.receiver)) {
                    case EAX: {
                        result.push_back(BYTE(0xB8));
                        const auto value = static_cast<int>(std::get<micro_asm::DNumber>(instruction.value).value);
                        result.push_back(BYTE(value & 0xFF));
                        result.push_back(BYTE((value >> 8) & 0xFF));
                        result.push_back(BYTE((value >> 16) & 0xFF));
                        result.push_back(BYTE((value >> 24) & 0xFF));
                        break;
                    }
                    case RAX: {
                        const std::vector opcode = {
                            BYTE(0x48), BYTE(0xB8)
                        };
                        result.insert(result.end(), opcode.begin(), opcode.end());
                        const auto value = std::get<micro_asm::DNumber>(instruction.value).value;
                        addLongToVector(result, value);
                        break;
                    }
                    case RDI: {
                        const std::vector opcode = {
                            BYTE(0x48), BYTE(0xC7), BYTE(0xC7)
                        };
                        result.insert(result.end(), opcode.begin(), opcode.end());
                        const auto value = static_cast<int>(std::get<micro_asm::DNumber>(instruction.value).value);
                        result.push_back(BYTE(value & 0xFF));
                        result.push_back(BYTE((value >> 8) & 0xFF));
                        result.push_back(BYTE((value >> 16) & 0xFF));
                        result.push_back(BYTE((value >> 24) & 0xFF));
                    }
                }
            }

            return result;
        }
    }
}

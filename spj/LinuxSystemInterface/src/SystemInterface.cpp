#include "api/ASystemInterface.hpp"

/*
 * X86-64 register map
 * GENERAL (32 bit):
 * EAX - 0000
 * EBX - 0001
 * ECX - 0002
 * EDX - 0003
 * ESI - 0004
 * EDI - 0005
 * GENERAL (64 bit):
 * RAX - 0100
 * RBX - 0101
 * RCX - 0102
 * RDX - 0103
 * RSI - 0104
 * RDI - 0105
 * STACK:
 * EBP - 9006
 * ESP - 9007
 *
 */

namespace ps::SystemInterface {
    struct DData {
        Compiler::code_generation::micro_asm::ERegister return_number_register;
        Compiler::code_generation::micro_asm::ERegister system_call_id_register;
        Compiler::code_generation::micro_asm::ERegister system_call_arg1_register;
    };
    inline DData _data;
    extern "C" {
        DInfo info() {
            return DInfo {
                .name = "Linux",
                .id = 0x01,
                .exit_code_register = _data.system_call_arg1_register
            };
        }
        std::vector<Compiler::code_generation::micro_asm::AOperation> exit() {
            using namespace Compiler::code_generation;
            return {
                micro_asm::DMove {
                    .receiver = _data.system_call_id_register,
                    .value = micro_asm::DNumber {
                        .size = micro_asm::DNumber::ESize::INT32,
                        .value = 60
                    }
                },
                micro_asm::EZeroOperation::SYSTEM_CALL
            };
        }
        Compiler::code_generation::micro_asm::DReceiver returnRegister(Compiler::parser::nodes::types::AType type) {
            if (Compiler::parser::nodes::types::isNumber(type))
                return _data.return_number_register;
            return static_cast<Compiler::code_generation::micro_asm::ERegister>(0);
        }
        void init(const std::string &encoder_name) {
            if (encoder_name == "x86_64") {
                _data = DData {
                    .return_number_register = 0,
                    .system_call_id_register = 100, // RAX
                    .system_call_arg1_register = 105 // RDI
                };
            }
        }
    }
}

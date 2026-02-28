#include "FLoad.hpp"

#include <map>
#include <boost/dll.hpp>

namespace ps::Compiler::encoders_manager {
    Encoder::Self load(std::string path) {
        boost::dll::shared_library lib(path);
        auto info = lib.get<Encoder::InfoFunction>("info");
        return Encoder::Self {
            .info = info(),
            .move = lib.get<Encoder::MoveFunction>("move"),
        };
    }

    std::vector<unsigned char> encode(Encoder::Self encoder, _PR_ASMS instructions) {
        std::vector<unsigned char> result;
        std::map<long long, code_generation::micro_asm::DFunctionDefine> export_functions;

        for (auto inst : instructions) {
            switch (inst.index()) {
                case code_generation::micro_asm::identifiers::ZERO_OPERATION: {
                    auto enc = _::encodeZeroOperation(
                        encoder,
                        std::get<code_generation::micro_asm::EZeroOperation>(inst)
                    );
                    result.insert(result.end(), enc.begin(), enc.end());
                    break;
                }
                case code_generation::micro_asm::identifiers::FUNCTION_DEFINE: {
                    export_functions.insert( {
                            static_cast<long long>(result.size()),
                            std::get<code_generation::micro_asm::DFunctionDefine>(inst)
                        }
                    );
                    break;
                }
                case code_generation::micro_asm::identifiers::MOVE: {
                    auto enc = encoder.move(std::get<code_generation::micro_asm::DMove>(inst));
                    result.insert(result.end(), enc.begin(), enc.end());
                    break;
                }
            }
        }

        return result;
    }

    std::vector<unsigned char> _::encodeZeroOperation(
            Encoder::Self encoder,
            code_generation::micro_asm::EZeroOperation instruction
        ) {
        return encoder.info.zero_operations[instruction];
    }
}

#include "Generator.hpp"

#include <algorithm>
#include <utility>

#include "src/frontend/FToString.hpp"

namespace ps::Compiler::code_generation {
    Generator::Generator(_PR_NODES nodes, SystemInterface::Self system_interface)
    : _nodes(std::move(nodes)), _size(static_cast<long long>(nodes.size())),
      _system_interface(std::move(system_interface)) {}

    _PR_ASMS Generator::generate() {
        for (const auto& node : _nodes) {
            generateUnknown(node);
            _position++;
        }

        return _result;
    }

    void Generator::generateUnknown(const parser::nodes::ANode& node) {
        switch (node.index()) {
            case parser::nodes::indicators::FUNCTION_DEFINE:
                generateFunctionDefine(std::get<parser::nodes::DFunctionDefine>(node));
                break;
            case parser::nodes::indicators::RETURN: {
                auto ret = std::get<parser::nodes::DReturn>(node);
                if (_flags.is_main) {
                    _save_to = _system_interface.info.exit_code_register;
                    generateUnknown(*ret.node);
                    auto i = _system_interface.exit();
                    _result.insert(_result.end(), i.begin(), i.end());
                    _flags.is_main = false;
                } else generateReturn(ret);
                break;
            }
            case parser::nodes::indicators::NUMBER:
                generateNumber(std::get<long long>(node));
                break;
            case parser::nodes::indicators::VARIABLE: {
                auto var = std::get<parser::nodes::DVariable>(node);
                break;
            }
            case parser::nodes::indicators::DELETE: {
                break;
            }
        }
    }

   void Generator::generateFunctionDefine(const parser::nodes::DFunctionDefine &node) {
        std::vector<micro_asm::DFunctionDefine::DMiniArgument> args;

        if (node.name == "main")
            _flags.is_main = true;

        for (const auto& arg : node.arguments) {
            args.push_back(
                micro_asm::DFunctionDefine::DMiniArgument {
                    .name = arg.name,
                    .type = frontend::toString(arg.type)
                }
            );
        }

        _result.emplace_back(
            micro_asm::DFunctionDefine {
                .name = node.name,
                .args = args,
                .return_type = frontend::toString(node.return_type)
            }
        );

        // check for numbers
        if (std::holds_alternative<parser::nodes::types::EPrimitive>(node.return_type))
            switch (std::get<parser::nodes::types::EPrimitive>(node.return_type)) {
                case parser::nodes::types::EPrimitive::BYTE8:
                    _current_number_type = micro_asm::DNumber::ESize::BYTE8;
                    break;
                case parser::nodes::types::EPrimitive::SHORT16:
                    _current_number_type = micro_asm::DNumber::ESize::SHORT16;
                    break;
                case parser::nodes::types::EPrimitive::INTEGER32:
                    _current_number_type = micro_asm::DNumber::ESize::INT32;
                    break;
                case parser::nodes::types::EPrimitive::LONG64:
                    _current_number_type = micro_asm::DNumber::ESize::LONG64;
                    break;
                default: break;
            }

        for (const auto& child : node.children) {
            generateUnknown(child);
        }
    }

   void Generator::generateReturn(const parser::nodes::DReturn& node) {
        _save_to = _system_interface.returnRegister(parser::nodes::types::EPrimitive::INTEGER32);
        generateUnknown(*node.node);
        _result.emplace_back(micro_asm::EZeroOperation::RETURN);
    }

   void Generator::generateNumber(long long node) {
        _result.emplace_back(micro_asm::DMove {
                .receiver = _save_to,
                .value = micro_asm::DNumber {
                    .size = _current_number_type,
                    .value = node
                }
            }
        );
   }
}

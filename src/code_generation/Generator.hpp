#pragma once
#include <vector>

#include "DMAsm.hpp"
#include "src/parser/nodes/DMNodes.hpp"
#include "src/utils/Shortcuts.hpp"
#include "src/utils/Generator.hpp"
#include "systems_interfaces_manager/ASystemInterface.hpp"

namespace ps::Compiler::code_generation {
    class Generator {
    public:
        explicit Generator(_PR_NODES nodes, SystemInterface::Self system_inteface);

        _PR_ASMS generate();

    private:
        void generateUnknown(const parser::nodes::ANode& node);
        void generateFunctionDefine(const parser::nodes::DFunctionDefine& node);
        void generateReturn(const parser::nodes::DReturn& node);
        void generateNumber(long long node);

        _PR_ASMS _result;
        _PR_NODES _nodes;
        micro_asm::DReceiver _save_to;
        micro_asm::DNumber::ESize _current_number_type = micro_asm::DNumber::ESize::BYTE8;
        _PR_SIZE _position = 0;
        DFlags _flags;
        const _PR_SIZE _size;
        const SystemInterface::Self _system_interface;
    };

}

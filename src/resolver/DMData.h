#pragma once

#include "src/parser/nodes/DMTypes.hpp"

namespace ps::Compiler::resolver {
    namespace entities {
        struct DA {
            std::string name;
            parser::nodes::types::AType type;
        };
    }

    struct DContext {
        std::optional<std::string> parent;
        std::optional<parser::nodes::types::AType> type_of_instruction;
        std::vector<entities::DA> variables;
        std::vector<entities::DA> consts;
    };
}
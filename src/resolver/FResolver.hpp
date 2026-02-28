#pragma once

#include <vector>

#include "MError.hpp"
#include "src/parser/nodes/DMNodes.hpp"
#include "src/utils/Shortcuts.hpp"
#include "DMData.h"

namespace ps::Compiler::resolver {
    std::vector<errors::DError> resolve(const _PR_NODES& nodes);
    namespace _ {
        std::vector<errors::DError> resolveUnknown(
            parser::nodes::ANode node,
            DContext& context
        );
        std::vector<errors::DError> resolveFunctionDefine(
            const parser::nodes::DFunctionDefine& node,
            DContext& context
        );
        std::vector<errors::DError> resolveBinaryOperation(
            const parser::nodes::DBinaryOperation& node,
            DContext& context
        );
        std::optional<errors::DError> resolveIdentifier(
            const std::string& target,
            const DContext& context
        );
        namespace check {
            std::optional<errors::DError> type(
                const std::string& target,
                parser::nodes::types::AType type_of_target,
                const DContext& context
            );
            std::variant<parser::nodes::types::AType, errors::DError> found(
                const std::string& target,
                const DContext& context
            );
        }
    }
}

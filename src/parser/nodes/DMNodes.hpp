#pragma once

#include <memory>
#include <string>
#include <variant>
#include <vector>
#include "EMModifiers.hpp"
#include "ANode.hpp"
#include "DMTypes.hpp"

namespace ps::Compiler::parser::nodes {
    struct DFunctionArgument {
        std::string name;
        types::AType type;
        std::shared_ptr<ANode> default_value;
    };

    struct DVariable final : public DFunctionArgument {
        DVariable(
            const DFunctionArgument &parent,
            const modifiers::EEditable editable,
            const modifiers::EPrivacy privacy)
            : DFunctionArgument(parent), editable(editable), privacy(privacy) {}
        modifiers::EEditable editable;
        modifiers::EPrivacy privacy;
    };

    struct DFunctionDefine final {
        std::string name;
        modifiers::EPrivacy privacy;
        types::AType return_type;
        std::vector<DFunctionArgument> arguments;
        std::vector<ANode> children;
    };

    struct DBinaryOperation final {
        enum class EType {
            PLUS,
            MINUS,
            MULTIPLY,
            DIVIDE,
            POWER
        };
        std::shared_ptr<ANode> first;
        std::shared_ptr<ANode> second;
        EType type;
    };

    struct DString final {
        enum class EType {
            IDENTIFIER,
            TEXT
        };
        std::string data;
        EType type;
    };

    struct DReturn final {
        std::shared_ptr<ANode> node;
    };

    struct DDelete final {
        std::shared_ptr<ANode> node;
    };
}

#include "FParseVariables.hpp"
#include "FParseModifiers.hpp"
#include "FParseOther.hpp"
#include "src/parser/FRouter.hpp"

namespace ps::Compiler::parser::process {
    nodes::DVariable variable(Cursor& cursor) {
        auto privacy = modifiers::privacy(cursor.getType());

        const auto editable = modifiers::editable(cursor.getType());
        cursor.next();

        const auto name = std::get<std::string>(cursor.getValue());
        cursor.next();

        if (!(cursor.match(lexer::tokens::EType::KS_COLON) && cursor.expect(lexer::tokens::EType::LIT_IDENTIFIER)))
            throw std::runtime_error("Not valid!!!");
        cursor.next();

        const auto type = other::type(cursor);

        std::shared_ptr<nodes::ANode> default_value = nullptr;
        if (cursor.match(lexer::tokens::EType::KS_EQUAL)) {
            cursor.next();
            default_value = std::make_shared<nodes::ANode>(parseUnknown(cursor));
        }

        return nodes::DVariable (
            nodes::DFunctionArgument {
                .name = name,
                .type = type,
                .default_value = default_value
            },
            editable,
            privacy
        );
    }
}

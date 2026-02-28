#include "FParseFunctions.hpp"

#include <iostream>

#include "FParseModifiers.hpp"
#include "FParseOther.hpp"
#include "src/parser/FRouter.hpp"
#include "src/parser/nodes/DMTypes.hpp"

namespace ps::Compiler::parser::process::functions {
    nodes::DFunctionDefine define(Cursor& cursor) {
        const auto privacy = modifiers::privacy(cursor.getType());
        cursor.next();

        const auto name = std::get<std::string>(cursor.getValue());
        cursor.go(2);

        std::vector<nodes::DFunctionArgument> args;
        if (!cursor.match(lexer::tokens::EType::KS_RIGHT_ROUND_BRACKET)) {
            args = arguments(cursor);
        }
        cursor.next();

        nodes::types::AType type;
        if (cursor.match(lexer::tokens::EType::KS_RIGHT_ARROW)) {
            cursor.next();
            type = other::type(cursor);
        }
        else type = nodes::types::EPrimitive::EMPTY0;

        cursor.next();
        cursor.tab_level++;
        std::vector<nodes::ANode> children;

        while (!cursor.isEnd()) {
            if (cursor.match(lexer::tokens::EType::KS_NEWLINE)) {
                if (cursor.isEnd(1)) goto end;
                if (!cursor.expect(lexer::tokens::EType::KS_INDENT)) goto end;
                cursor.next();
                if (cursor.tab_level > std::get<long long>(cursor.getValue())) goto end;
            }
            children.push_back(parseUnknown(cursor));
        }
        end:
        cursor.tab_level--;

        return nodes::DFunctionDefine {
            .name = name,
            .privacy = privacy,
            .return_type = type,
            .arguments = args,
            .children = children
        };
    }

    std::vector<nodes::DFunctionArgument> arguments(Cursor &cursor) {
        std::vector<nodes::DFunctionArgument> result;

        while (!cursor.isEnd()) {
            const auto name = std::get<std::string>(cursor.getValue());
            cursor.go(2);
            const auto type = other::type(cursor);

            std::shared_ptr<nodes::ANode> default_value = nullptr;

            if (cursor.match(lexer::tokens::EType::KS_EQUAL)) {
                cursor.next();
                default_value = std::make_shared<nodes::ANode>(parseUnknown(cursor));
            }

            result.push_back(
                nodes::DFunctionArgument {
                    .name = name,
                    .type = type,
                    .default_value = default_value
                }
            );

            if (cursor.match(lexer::tokens::EType::KS_RIGHT_ROUND_BRACKET))
                break;
             if (cursor.match(lexer::tokens::EType::KS_COMMA)) {
                 cursor.next();
             }
        }

        return result;
    }
}

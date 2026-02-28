#include "FRouter.hpp"

#include "process/FParseFunctions.hpp"
#include "process/FParseVariables.hpp"

namespace ps::Compiler::parser {
    _PR_NODES parse(_PR_TOKENS from) {
        _PR_NODES result;
        Cursor cursor = Cursor(from);
        _size_of_tokens = static_cast<_PR_SIZE>(from.size());

        while (!cursor.isEnd()) {
            if (!(cursor.match(lexer::tokens::EType::KS_INDENT) and cursor.expect(lexer::tokens::EType::KS_NEWLINE)))
                result.push_back(parseUnknown(cursor));
            cursor.nextConstruction();
        }

        return result;
    }

    nodes::ANode parseUnknown(Cursor& cursor) {
        if (cursor.getPosition() + 1 < _size_of_tokens) {
            while (cursor.match(lexer::tokens::EType::KS_NEWLINE) or cursor.match(lexer::tokens::EType::KS_INDENT) or cursor.match(lexer::tokens::EType::KS_COLON))
                cursor.next();
        }

        if (_::checkFunctionDefine(cursor)) {
            return process::functions::define(cursor);
        }

        if (_::checkVariable(cursor)) {
            return process::variable(cursor);
        }

        if (cursor.match(lexer::tokens::EType::KW_RETURN)) {
            cursor.next();
            return nodes::DReturn {
                .node = std::make_shared<nodes::ANode>(parseUnknown(cursor))
            };
        }

        if (cursor.match(lexer::tokens::EType::KW_DELETE)) {
            cursor.next();
            return nodes::DDelete {
                .node = std::make_shared<nodes::ANode>(parseUnknown(cursor))
            };
        }

        nodes::ANode temp;

        if (cursor.match(lexer::tokens::EType::LIT_INTEGER)) {
            temp = std::get<long long>(cursor.getValue());
            cursor.next();
        }

        else if (cursor.match(lexer::tokens::EType::LIT_IDENTIFIER)) {
            temp = nodes::DString {
                .data = std::get<std::string>(cursor.getValue()),
                .type = nodes::DString::EType::IDENTIFIER
            };
            cursor.next();
        }
        else if (cursor.match(lexer::tokens::EType::LIT_TEXT)) {
            temp = nodes::DString {
                .data = std::get<std::string>(cursor.getValue()),
                .type = nodes::DString::EType::TEXT
            };
            cursor.next();
        }

        if (temp.valueless_by_exception())
            throw std::runtime_error("Unknown construction");

        if (cursor.match(lexer::tokens::EType::KS_POWER)) {
            cursor.next();
            return nodes::DBinaryOperation {
                .first = std::make_shared<nodes::ANode>(temp),
                .second = std::make_shared<nodes::ANode>(parseUnknown(cursor)),
                .type = nodes::DBinaryOperation::EType::POWER
            };
        }
        //if (cursor.match(lexer::tokens::EType::KS))


        return temp;
    }

    namespace _ {
        bool checkFunctionDefine(Cursor& cursor) {
            constexpr char FUNCTION_SIZE = 5;
            if (cursor.getPosition() + FUNCTION_SIZE >= _size_of_tokens)
                return false;

            const auto cond_privacy =
                cursor.match(lexer::tokens::EType::KW_PUBLIC)
                || cursor.match(lexer::tokens::EType::KW_PRIVATE)
                || cursor.match(lexer::tokens::EType::KW_FAMILY);

            return cond_privacy
                and cursor.expect(lexer::tokens::EType::LIT_IDENTIFIER);
        }

        bool checkVariable(Cursor &cursor) {
            constexpr char VARIABLE_SIZE = 3;
            if (cursor.getPosition() + VARIABLE_SIZE >= _size_of_tokens)
                return false;

            return
                cursor.match(lexer::tokens::EType::KS_DOLLAR)
                && cursor.expect(lexer::tokens::EType::LIT_IDENTIFIER);
        }
    }
}

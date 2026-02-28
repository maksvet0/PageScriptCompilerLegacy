#include "FRouter.hpp"

#include <format>
#include "process/FTokenizeLiterals.hpp"

namespace ps::Compiler::lexer {
    _PR_TOKENS tokenize(const std::string &text) {
        auto cursor = Cursor(text);
        _PR_TOKENS result;
        size_of_text = static_cast<long long>(text.length());
        result.reserve(size_of_text / 5);

        while (!cursor.isEnd()) {
            if (cursor.match('#')) {
                while (!cursor.isEnd() && !cursor.match('\n'))
                    cursor.next();
                continue;
            }
            if (cursor.match('\n') and cursor.isMeaningNewline()) {
                result.push_back(
                    tokens::DToken {
                        .type = tokens::EType::KS_NEWLINE
                    }
                );
                cursor.next();
                continue;
            }

            if (cursor.isTab()) {
                long long size = 0;
                while (cursor.isTab()) {
                    size++;
                    cursor.go(4);
                }
                result.push_back(
                    tokens::DToken {
                        .type = tokens::EType::KS_INDENT,
                        .value = size
                    }
                );
                continue;
            }
            if (cursor.match('-') and cursor.expect('>')) {
                cursor.go(2);
                result.push_back(
                    tokens::DToken {
                        .type = tokens::EType::KS_RIGHT_ARROW
                    }
                );
            }
            if (!cursor.isWhitespace())
                result.push_back(tokenizeLiteral(cursor));

            if (cursor.getPosition() + 1 < size_of_text)
                cursor.next();
            else break;
        }

        return result;
    }

    tokens::DToken tokenizeLiteral(Cursor& cursor) {
        if ((cursor.isAlphaNumeric() or cursor.match('_')) and !cursor.isNumeric()) {
            auto value = tokenize_literals::tokenizeIdentifier(cursor);
            if (!_::keywords.contains(value))
                return tokens::DToken {
                    .type = tokens::EType::LIT_IDENTIFIER,
                    .value = value
                };

            return tokens::DToken {
                .type = _::keywords.at(value)
            };
        }
        if (cursor.match('-') or cursor.isNumeric()) {
            const auto coll = tokenize_literals::collectNumber(cursor);

            if (coll.contains('.'))
                return tokens::DToken {
                    .type = tokens::EType::LIT_DOUBLE64,
                    .value = std::stod(coll)
                };

            return tokens::DToken {
                .type = tokens::EType::LIT_INTEGER,
                .value = std::stoll(coll)
            };
        }

        if (cursor.match('"'))
            return tokens::DToken {
                .type = tokens::EType::LIT_TEXT,
                .value = tokenize_literals::tokenizeText(cursor)
            };

        if (_::key_symbols.contains(cursor.getCurrentChar()))
            return tokens::DToken {
                .type = _::key_symbols.at(cursor.getCurrentChar())
            };

        return tokens::DToken {
            .type = tokens::EType::ERROR,
            .value = std::to_string(cursor.getCurrentChar())
        };
    }
}

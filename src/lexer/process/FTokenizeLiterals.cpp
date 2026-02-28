#include "FTokenizeLiterals.hpp"

#include <ostream>
#include <string>

namespace ps::Compiler::lexer::tokenize_literals {
    std::string tokenizeIdentifier(Cursor& cursor) {
        std::string text;

        while (!cursor.isEnd()) {
            if (cursor.isAlphaNumeric() or cursor.match('_')) {
                text += cursor.getCurrentChar();
                cursor.next();
            } else {
                cursor.go(-1);
                break;
            }
        }

        return text;
    }

    std::string tokenizeText(Cursor& cursor) {
        std::string text;

        cursor.next();

        while (!cursor.isEnd()) {
            if (!cursor.match('"')) {
                text += cursor.getCurrentChar();
                cursor.next();
            } else {
                cursor.go(-1);
                break;
            }
        }

        return text;
    }

    std::string collectNumber(Cursor& cursor) {
        std::string result;
        if (cursor.match('-')) {
            result += '-';
            cursor.next();
        }

        while (!cursor.isEnd()) {
            if (cursor.isNumeric() or cursor.match('.')) {
                result += cursor.getCurrentChar();
                cursor.next();
            } else {
                cursor.go(-1);
                break;
            }
        }

        return result;
    }
}

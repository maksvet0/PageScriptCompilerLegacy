#pragma once

#include <string>
#include "src/utils/Shortcuts.hpp"

namespace ps::Compiler::lexer {
    class Cursor final {
    public:
        Cursor(std::string text);

        /*
         * next() is increments position in text by 1
         */
        void next();
        /*
         * go(unsigned long long to) is increments position in text by `to` variable
         */
        void go(_PR_SIZE to);
        /*
         * match(char other) is checking current char (match `position` variable in text) for matching `other` variable
         */
        [[nodiscard]] bool match(char other) const;
        /*
         * expect(char other, unsigned long long to) is checking next char (match `position + to` term in text) for matching `other` variable
         */
        [[nodiscard]] bool expect(char other, _PR_SIZE to = 1) const;
        /*
         * isAlphaNumeric() is checking current char for letter or digit
         */
        [[nodiscard]] bool isAlphaNumeric() const;
        /*
         * isNumeric() is checking current char for digit
         */
        [[nodiscard]] bool isNumeric() const;
        /*
         * isWhitespace() is checking current char for whitespace
         */
        [[nodiscard]] bool isWhitespace() const;
        [[nodiscard]] bool isTab() const;
        [[nodiscard]] bool isMeaningNewline() const;
        /*
         * getPosition() is returning current position in text
         */
        [[nodiscard]] _PR_SIZE getPosition() const;
        [[nodiscard]] bool isEnd() const;
        [[nodiscard]] char getCurrentChar() const;

    private:
        const std::string _text;
        _PR_SIZE _position = 0;
    };
}

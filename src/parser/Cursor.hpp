#pragma once

#include <vector>
#include "../lexer/tokens/DToken.hpp"
#include "src/utils/Shortcuts.hpp"

namespace ps::Compiler::parser {
    class Cursor {
    public:
        Cursor(const _PR_TOKENS& tokens);

        _PR_SIZE tab_level = 0;

        void next();
        void go(_PR_SIZE position);
        void nextConstruction();
        void skipTabs();

        [[nodiscard]] bool match(lexer::tokens::EType type) const;
        [[nodiscard]] bool match(const lexer::tokens::DValue &value) const;
        [[nodiscard]] bool match(lexer::tokens::EType type, lexer::tokens::DValue value) const;

        [[nodiscard]] bool expect(lexer::tokens::EType type) const;
        [[nodiscard]] bool expect(const lexer::tokens::DValue &value) const;
        [[nodiscard]] bool expect(lexer::tokens::EType type, const lexer::tokens::DValue &value) const;

        [[nodiscard]] bool isEnd() const;
        [[nodiscard]] bool isEnd(_PR_SIZE position) const;

        [[nodiscard]] _PR_SIZE getPosition() const;
        [[nodiscard]] lexer::tokens::DValue getValue() const;
        [[nodiscard]] lexer::tokens::EType getType() const;

    private:
        const _PR_TOKENS _tokens;
        _PR_SIZE _position = 0;
    };
}

#include "FParseModifiers.hpp"

namespace ps::Compiler::parser::process::modifiers {
    nodes::modifiers::EPrivacy privacy(const lexer::tokens::EType from) {
        switch (from) {
            case lexer::tokens::EType::KW_PUBLIC:
                return nodes::modifiers::EPrivacy::PUBLIC;
            case lexer::tokens::EType::KW_PRIVATE:
                return nodes::modifiers::EPrivacy::PRIVATE;
            case lexer::tokens::EType::KW_FAMILY:
                return nodes::modifiers::EPrivacy::FAMILY;
            default: break;
        }

        return nodes::modifiers::EPrivacy::PRIVATE;
    }

    nodes::modifiers::EEditable editable(lexer::tokens::EType from) {
        switch (from) {
            case lexer::tokens::EType::KS_DOLLAR:
                return nodes::modifiers::EEditable::EDITABLE;
            default: break;
        }

        return nodes::modifiers::EEditable::CONST;
    }
}

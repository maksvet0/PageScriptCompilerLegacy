#include "Cursor.hpp"

#include <stdexcept>

namespace ps::Compiler::parser {
    Cursor::Cursor(const _PR_TOKENS& tokens) : _tokens(tokens) {}

    void Cursor::next() {
        if (_position >= _tokens.size())
            throw std::out_of_range("[ОШИБКА] Выход за пределы!");

        _position++;
    }

    void Cursor::go(const _PR_SIZE position) {
        if (_position >= _tokens.size())
            throw std::out_of_range("[ОШИБКА] Выход за пределы!");

        _position += position;
    }

    void Cursor::nextConstruction() {
        if (!(_position + 1 >= _tokens.size()))
            next();
        if (match(lexer::tokens::EType::KS_NEWLINE) && _position + 1 >= _tokens.size()) {
            next();
        }
    }

    void Cursor::skipTabs() {
        if (tab_level != 0)
            go(tab_level + 2);
    }

    bool Cursor::match(const lexer::tokens::EType type) const {
        if (_position >= _tokens.size()) return false;

        return _tokens[_position].type == type;
    }

    bool Cursor::match(const lexer::tokens::DValue& value) const {
        if (_tokens[_position].value.valueless_by_exception()) return false;
        return _tokens[_position].value == value;
    }

    bool Cursor::match(lexer::tokens::EType type, lexer::tokens::DValue value) const {
        return match(type) and match(value);
    }

    bool Cursor::expect(const lexer::tokens::EType type) const {
        return _tokens.at(_position + 1).type == type;
    }

    bool Cursor::expect(const lexer::tokens::DValue& value) const {
        if (_tokens[_position + 1].value.valueless_by_exception()) return false;
        return _tokens[_position + 1].value == value;
    }

    bool Cursor::expect(const lexer::tokens::EType type, const lexer::tokens::DValue& value) const {
        return expect(type) and expect(value);
    }

    bool Cursor::isEnd() const {
        return _position >= _tokens.size();
    }

    bool Cursor::isEnd(long long position) const {
        return _position + position >= _tokens.size();
    }

    long long Cursor::getPosition() const {
        return _position;
    }

    lexer::tokens::DValue Cursor::getValue() const {
        if (_tokens[_position].value.valueless_by_exception())
            throw std::out_of_range("No value!");
        return _tokens[_position].value;
    }

    lexer::tokens::EType Cursor::getType() const {
        return _tokens[_position].type;
    }
}

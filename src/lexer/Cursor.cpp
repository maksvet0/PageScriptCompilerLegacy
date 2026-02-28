#include "Cursor.hpp"

#include <stdexcept>
#include <utility>

namespace ps::Compiler::lexer {
    Cursor::Cursor(std::string text) : _text(std::move(text)) {}

    void Cursor::next() {
        if (_position >= _text.size())
            throw std::out_of_range("Out of text");

        _position++;
    }

    void Cursor::go(const _PR_SIZE to) {
        if (_position >= _text.size())
            throw std::out_of_range("Out of text");

        _position += to;
    }

    bool Cursor::match(const char other) const {
        return _text[_position] == other;
    }

    bool Cursor::expect(const char other, const _PR_SIZE to) const {
        if (_position + to >= _text.size() or _position + to < 0)
            return false;
        return _text[_position + to] == other;
    }

    bool Cursor::isAlphaNumeric() const {
        return std::isalnum(_text[_position]);
    }

    bool Cursor::isNumeric() const {
        return std::isdigit(_text[_position]);
    }

    bool Cursor::isWhitespace() const {
        return std::isspace(_text[_position]);
    }

    bool Cursor::isTab() const {
        return _text[_position] == ' ' and _text[_position + 1] == ' '
            and _text[_position + 2] == ' ' and _text[_position + 3] == ' ';
    }

    bool Cursor::isMeaningNewline() const {
        if (_position - 1 < 0) return false;
        return !(_text[_position - 1] == '\n' and _text[_position] == '\n');
    }

    _PR_SIZE Cursor::getPosition() const {
        return _position;
    }

    bool Cursor::isEnd() const {
        return _position >= _text.size();
    }

    char Cursor::getCurrentChar() const {
        return _text[_position];
    }
}

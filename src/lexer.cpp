#include "lexer.hpp"
#include <cctype>

Lexer::Lexer(const std::string& source) : source(source), pos(0), line(1) {}

char Lexer::peek() {
    if (pos >= source.length()) return '\0';
    return source[pos];
}

char Lexer::advance() {
    if (pos >= source.length()) return '\0';
    char c = source[pos++];
    if (c == '\n') line++;
    return c;
}

void Lexer::skipWhitespace() {
    while (true) {
        char c = peek();
        if (isspace(c)) {
            advance();
        } else if (c == '/' && source[pos+1] == '/') {
            // Comentario de línea
            while (peek() != '\n' && peek() != '\0') advance();
        } else {
            break;
        }
    }
}

std::vector<Token> Lexer::tokenize() {
    std::vector<Token> tokens;
    while (true) {
        Token t = readNext();
        tokens.push_back(t);
        if (t.type == TokenType::END_OF_FILE) break;
    }
    return tokens;
}

Token Lexer::readNext() {
    skipWhitespace();

    char c = peek();
    if (c == '\0') return {TokenType::END_OF_FILE, "", line};

    if (isalpha(c)) {
        std::string val;
        while (isalnum(peek()) || peek() == '_') {
            val += advance();
        }
        if (val == "is") return {TokenType::KEYWORD_IS, val, line};
        if (val == "ui") return {TokenType::KEYWORD_UI, val, line};
        if (val == "isclicking") return {TokenType::IDENTIFIER, val, line};
        if (val == "onhover") return {TokenType::IDENTIFIER, val, line};

        // Comprobar si es una dimension tipo 12x50 (aunque empieza por numero usualmente)
        // Pero si es algo como "full" es un VALUE
        if (val == "full") return {TokenType::VALUE, val, line};

        return {TokenType::IDENTIFIER, val, line};
    }

    if (isdigit(c)) {
        std::string val;
        bool isDim = false;
        while (isdigit(peek()) || peek() == 'x') {
            if (peek() == 'x') isDim = true;
            val += advance();
        }
        if (isDim) return {TokenType::DIMENSION, val, line};
        return {TokenType::VALUE, val, line}; // Podria ser un numero
    }

    if (c == '#') {
        std::string val;
        val += advance();
        while (isalnum(peek())) {
            val += advance();
        }
        return {TokenType::COLOR, val, line};
    }

    if (c == '"') {
        advance(); // "
        std::string val;
        while (peek() != '"' && peek() != '\0') {
            val += advance();
        }
        if (peek() == '"') advance();
        return {TokenType::STRING, val, line};
    }

    advance();
    switch (c) {
        case '{': return {TokenType::LBRACE, "{", line};
        case '}': return {TokenType::RBRACE, "}", line};
        case '(': return {TokenType::LPAREN, "(", line};
        case ')': return {TokenType::RPAREN, ")", line};
        case ';': return {TokenType::SEMICOLON, ";", line};
    }

    return {TokenType::UNKNOWN, std::string(1, c), line};
}

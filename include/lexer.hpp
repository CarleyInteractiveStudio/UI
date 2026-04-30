#ifndef LEXER_HPP
#define LEXER_HPP

#include <string>
#include <vector>

enum class TokenType {
    KEYWORD_IS,
    KEYWORD_UI,
    IDENTIFIER,
    LBRACE, RBRACE,
    LPAREN, RPAREN,
    SEMICOLON,
    COLOR,
    DIMENSION, // e.g. 12x50
    STRING,    // e.g. "Hola"
    VALUE, // e.g. full, or other strings
    END_OF_FILE,
    UNKNOWN
};

struct Token {
    TokenType type;
    std::string value;
    int line;
};

class Lexer {
public:
    Lexer(const std::string& source);
    std::vector<Token> tokenize();

private:
    std::string source;
    size_t pos;
    int line;

    char peek();
    char advance();
    void skipWhitespace();
    Token readNext();
};

#endif

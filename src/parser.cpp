#include "parser.hpp"
#include <stdexcept>

Parser::Parser(const std::vector<Token>& tokens) : tokens(tokens), pos(0) {}

Token Parser::peek() {
    if (pos >= tokens.size()) return {TokenType::END_OF_FILE, "", -1};
    return tokens[pos];
}

Token Parser::advance() {
    if (pos >= tokens.size()) return {TokenType::END_OF_FILE, "", -1};
    return tokens[pos++];
}

bool Parser::match(TokenType type) {
    if (peek().type == type) {
        advance();
        return true;
    }
    return false;
}

Token Parser::expect(TokenType type, const std::string& message) {
    if (peek().type == type) return advance();
    throw std::runtime_error("Error en linea " + std::to_string(peek().line) + ": " + message + " (se encontro '" + peek().value + "')");
}

ASTNode Parser::parse() {
    ASTNode ast;
    while (peek().type != TokenType::END_OF_FILE) {
        if (peek().type == TokenType::KEYWORD_IS) {
            parseDeclaration(ast);
        } else if (peek().type == TokenType::KEYWORD_UI) {
            parseUI(ast);
        } else {
            advance(); // Ignorar o lanzar error
        }
    }
    return ast;
}

void Parser::parseDeclaration(ASTNode& ast) {
    advance(); // 'is'
    Token id = expect(TokenType::IDENTIFIER, "Se esperaba identificador despues de 'is'");
    ast.declarations.push_back(id.value);
    expect(TokenType::SEMICOLON, "Se esperaba ';' despues de declaracion");
}

void Parser::parseUI(ASTNode& ast) {
    advance(); // 'ui'
    expect(TokenType::LPAREN, "Se esperaba '(' despues de 'ui'");

    while (peek().type != TokenType::RPAREN && peek().type != TokenType::END_OF_FILE) {
        ast.ui_definitions.push_back(parseUIObject());
    }

    expect(TokenType::RPAREN, "Se esperaba ')' para cerrar 'ui'");
}

std::shared_ptr<UIObject> Parser::parseUIObject() {
    Token name = expect(TokenType::IDENTIFIER, "Se esperaba nombre de objeto");
    auto obj = std::make_shared<UIObject>();
    obj->name = name.value;

    expect(TokenType::LBRACE, "Se esperaba '{' despues del nombre del objeto");

    while (peek().type != TokenType::RBRACE && peek().type != TokenType::END_OF_FILE) {
        Token propName = expect(TokenType::IDENTIFIER, "Se esperaba nombre de propiedad");

        // El valor puede ser un IDENTIFIER (como 'full'), un COLOR, una DIMENSION, un STRING o un VALUE
        Token val = advance();
        if (val.type != TokenType::IDENTIFIER && val.type != TokenType::COLOR &&
            val.type != TokenType::DIMENSION && val.type != TokenType::VALUE &&
            val.type != TokenType::STRING) {
            throw std::runtime_error("Valor de propiedad invalido en linea " + std::to_string(val.line));
        }

        obj->properties.push_back({propName.value, val.value});
        expect(TokenType::SEMICOLON, "Se esperaba ';' despues del valor de propiedad");
    }

    expect(TokenType::RBRACE, "Se esperaba '}'");
    return obj;
}

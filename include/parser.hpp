#ifndef PARSER_HPP
#define PARSER_HPP

#include "lexer.hpp"
#include <map>
#include <memory>
#include <vector>

struct Property {
    std::string name;
    std::string value;
};

struct UIObject {
    std::string type;
    std::string name;
    std::vector<Property> properties;
    std::vector<std::shared_ptr<UIObject>> children;

    // Cache de posicion y tamano para el runtime
    int x = 0, y = 0, w = 0, h = 0;
};

struct ASTNode {
    std::vector<std::string> declarations;
    std::vector<std::shared_ptr<UIObject>> ui_definitions;
};

class Parser {
public:
    Parser(const std::vector<Token>& tokens);
    ASTNode parse();

private:
    std::vector<Token> tokens;
    size_t pos;

    Token peek();
    Token advance();
    bool match(TokenType type);
    Token expect(TokenType type, const std::string& message);

    void parseDeclaration(ASTNode& ast);
    void parseUI(ASTNode& ast);
    std::shared_ptr<UIObject> parseUIObject();
};

#endif

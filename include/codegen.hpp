#ifndef CODEGEN_HPP
#define CODEGEN_HPP

#include "parser.hpp"
#include <string>

class CodeGen {
public:
    CodeGen(const ASTNode& ast);
    std::string generateAssembly();

private:
    ASTNode ast;
    std::string result;

    void emitHeader();
    void emitData();
    void emitText();
    void emitFooter();
};

#endif

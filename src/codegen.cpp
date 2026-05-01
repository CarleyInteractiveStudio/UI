#include "codegen.hpp"
#include <sstream>

CodeGen::CodeGen(const ASTNode& ast) : ast(ast) {}

std::string CodeGen::generateAssembly() {
    result = "";
    emitHeader();
    emitData();
    emitText();
    emitFooter();
    return result;
}

void CodeGen::emitHeader() {
    result += "; Codigo generado por PCUI (Proyecto Carley de UI)\n";
    result += "; Para ensamblar: nasm -f elf64 output.asm -o output.o\n";
    result += "; Para linkear: ld output.o -o output\n\n";
    result += "section .text\n";
    result += "global _start\n\n";
}

void CodeGen::emitData() {
    result += "section .data\n";
    for (const auto& obj : ast.ui_definitions) {
        result += "    obj_" + obj->name + "_exists db 1\n";
        for (const auto& prop : obj->properties) {
             result += "    prop_" + obj->name + "_" + prop.name + " db \"" + prop.value + "\", 0\n";
        }
    }
    result += "\n";
}

void CodeGen::emitText() {
    result += "_start:\n";
    result += "    ; Salida por defecto si no hay runtime linkeado\n";
    result += "    mov rax, 60         ; syscall: exit\n";
    result += "    mov rdi, 0          ; error_code: 0\n";
    result += "    syscall\n";
}

void CodeGen::emitFooter() {
    result += "\n; Fin del codigo\n";
}

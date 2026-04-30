#include <iostream>
#include <fstream>
#include <sstream>
#include "lexer.hpp"
#include "parser.hpp"
#include "codegen.hpp"
#include "runtime.hpp"

// Funcion para convertir string hex a uint32
uint32_t parseHexColor(std::string hex) {
    if (hex[0] == '#') hex = hex.substr(1);
    // Para simplificar, si no es hex valido, devolvemos gris
    try {
        // En PCUI el usuario uso algo como #b12g12d34, lo cual no es hex estandar
        // Si no es hex estandar, usaremos un color aleatorio basado en el string para la demo
        if (hex.length() > 6) {
             return 0xFF556677;
        }
        return (uint32_t)std::stoul(hex, nullptr, 16);
    } catch (...) {
        return 0xFF888888;
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Uso: pcui <archivo.ui> [--run]" << std::endl;
        return 1;
    }

    std::ifstream file(argv[1]);
    if (!file.is_open()) {
        std::cerr << "No se pudo abrir el archivo: " << argv[1] << std::endl;
        return 1;
    }

    std::stringstream buffer;
    buffer << file.rdbuf();

    try {
        Lexer lexer(buffer.str());
        std::vector<Token> tokens = lexer.tokenize();

        Parser parser(tokens);
        ASTNode ast = parser.parse();

        CodeGen generator(ast);
        std::string assembly = generator.generateAssembly();

        std::ofstream outFile("output.asm");
        outFile << assembly;
        outFile.close();

        std::cout << "Compilacion exitosa. Archivo 'output.asm' generado." << std::endl;

        // Si se pasa --run, ejecutamos el motor de renderizado con los datos del AST
        if (argc > 2 && std::string(argv[2]) == "--run") {
            std::cout << "Iniciando motor de renderizado..." << std::endl;
            Runtime rt(800, 600);

            for (const auto& obj : ast.ui_definitions) {
                if (obj->name == "fondo") {
                    uint32_t color = 0xFFFFFFFF;
                    for (const auto& prop : obj->properties) {
                        if (prop.name == "color") color = parseHexColor(prop.value);
                    }
                    rt.fill(color);
                }
            }

            rt.run();
        }

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}

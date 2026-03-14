#include <iostream>
#include <string>
#include <stdexcept>
#include "yalex_parser.h"
#include "dfa_builder.h"
#include "code_gen.h"
#include "dot_gen.h"

static void print_usage(const char* prog) {
    std::cerr << "Uso: " << prog << " <input.yal> -o <output_base>\n";
}

int main(int argc, char* argv[]) {
    if (argc < 4) { print_usage(argv[0]); return 1; }

    std::string input_file, output_base;
    for (int i = 1; i < argc; i++) {
        std::string arg = argv[i];
        if (arg == "-o" && i+1 < argc) output_base = argv[++i];
        else if (arg[0] != '-') input_file = arg;
    }
    if (input_file.empty() || output_base.empty()) { print_usage(argv[0]); return 1; }

    std::cout << "=== Generador de Analizadores Lexicos YALex -> C++ ===\n";
    std::cout << "Archivo: " << input_file << "\n\n";

    try {
        // FASE 1: yalex_parser.cpp
        // Lee el .yal -> tabla de simbolos (macros let) + reglas de traduccion
        std::cout << "--- FASE 1: yalex_parser.cpp ---\n";
        YALexParser yalex_parser;
        YALexSpec spec = yalex_parser.parse(input_file);

        // FASE 2+3: regex_parser.cpp + regex_node.cpp + dfa_builder.cpp
        // Regex string -> arbol AST -> followpos -> AFD -> minimizacion
        std::cout << "--- FASE 2+3: regex_parser + regex_node + dfa_builder ---\n";
        DFABuilder builder;
        RegexNode* expr_tree = nullptr;
        int pos_count = 0;
        DFA dfa = builder.build(spec, expr_tree, pos_count);

        // VISUALIZACION: dot_gen.cpp
        // Arbol y AFD -> archivos .dot para Graphviz
        std::cout << "--- VISUALIZACION: dot_gen.cpp ---\n";
        DotGenerator dot_gen;
        if (expr_tree) dot_gen.generateExprTree(expr_tree, output_base+"_tree.dot", spec);
        dot_gen.generateDFA(dfa, spec, output_base+"_dfa.dot");

        // FASE 4: code_gen.cpp
        // AFD -> tabla de transiciones -> .cpp compilable con lexemeBegin y forward
        std::cout << "--- FASE 4: code_gen.cpp ---\n";
        CodeGenerator code_gen;
        code_gen.generate(dfa, spec, output_base);

        freeTree(expr_tree);

        std::cout << "=== Completado ===\n";
        std::cout << "Archivos generados:\n";
        std::cout << "  " << output_base << ".cpp\n";
        std::cout << "  " << output_base << "_tree.dot\n";
        std::cout << "  " << output_base << "_dfa.dot\n";
        std::cout << "Compilar: g++ -O2 -std=c++17 -o lexer " << output_base << ".cpp\n";
        std::cout << "Ejecutar: ./lexer <archivo>\n";

    } catch (const std::exception& e) {
        std::cerr << "\n[ERROR] " << e.what() << "\n";
        return 1;
    }
    return 0;
}

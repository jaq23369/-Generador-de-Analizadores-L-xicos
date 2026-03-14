CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Isrc
TARGET   = yalex_gen
SRCDIR   = src
OBJDIR   = build

SOURCES = $(SRCDIR)/main.cpp \
          $(SRCDIR)/yalex_parser.cpp \
          $(SRCDIR)/regex_node.cpp \
          $(SRCDIR)/regex_parser.cpp \
          $(SRCDIR)/dfa_builder.cpp \
          $(SRCDIR)/code_gen.cpp \
          $(SRCDIR)/dot_gen.cpp

OBJECTS = $(SOURCES:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)

.PHONY: all clean run example

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^
	@echo ""
	@echo "✓ Compilado exitosamente: ./$(TARGET)"

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(OBJDIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# ── Ejemplo: generar analizador para el .yal de ejemplo ──
example: all
	./$(TARGET) examples/example.yal -o examples/lexer_output
	@echo ""
	@echo "Compilando el analizador generado..."
	$(CXX) -O2 -std=c++17 -o examples/lexer examples/lexer_output.cpp
	@echo "✓ Listo. Prueba: ./examples/lexer examples/test_input.txt"

# ── Generar imágenes PNG del árbol y AFD (requiere graphviz) ──
dot: example
	@which dot > /dev/null 2>&1 && \
	  dot -Tpng examples/lexer_output_tree.dot -o examples/expr_tree.png && \
	  dot -Tpng examples/lexer_output_dfa.dot  -o examples/dfa.png && \
	  echo "✓ Imágenes generadas: examples/expr_tree.png y examples/dfa.png" || \
	  echo "⚠ Graphviz no instalado. Instalar con: sudo apt-get install graphviz"

clean:
	rm -rf $(OBJDIR) $(TARGET) examples/lexer_output* examples/lexer

# Generador de Analizadores Léxicos — YALex → C++

**Diseño de Lenguajes de Programación — Universidad del Valle de Guatemala**  
Joel Antonio Jaquez López - 23369 | Luis Gilberto Gonzalez Marroquín - 23353

---

## Descripción

Herramienta que lee un archivo de especificación **YALex** (`.yal`) y genera automáticamente un **Analizador Léxico en C++** funcional, junto con visualizaciones del Árbol de Expresión y el AFD minimizado.

---

## Arquitectura (4 Módulos)

```
Archivo .yal
    │
    ▼
┌─────────────────────────────────┐
│  Módulo 1: Procesador YALex     │  yalex_parser.cpp
│  • Lee el archivo línea a línea │
│  • Tabla de símbolos (let defs) │
│  • Expansión de macros          │
└────────────┬────────────────────┘
             │ Lista de reglas expandidas
             ▼
┌─────────────────────────────────┐
│  Módulo 2: Parser de Regex      │  regex_parser.cpp + regex_node.cpp
│  • Tokenizador de la regex      │
│  • Descenso recursivo           │
│  • Construye el AST             │
│  • Calcula firstpos/lastpos     │
└────────────┬────────────────────┘
             │ Árbol de Expresión (AST)
             ▼
┌─────────────────────────────────┐
│  Módulo 3: Generador de AFD     │  dfa_builder.cpp
│  • Construcción directa         │
│  • Calcula followpos            │
│  • AFD desde firstpos+followpos │
│  • Minimización por particiones │
└────────────┬────────────────────┘
             │ AFD minimizado
             ▼
┌─────────────────────────────────┐
│  Módulo 4: Generador de Código  │  code_gen.cpp + dot_gen.cpp
│  • Serializa tabla de trans.    │
│  • Inyecta acciones semánticas  │
│  • Genera .cpp compilable       │
│  • Genera .dot (Graphviz)       │
└────────────┬────────────────────┘
             │
             ▼
    lexer.cpp (analizador generado)
    lexer_tree.dot  (árbol)
    lexer_dfa.dot   (AFD)
```

---

## Compilar el Generador

```bash
make
# Produce: ./yalex_gen
```

Requiere: `g++` con soporte C++17.

---

## Uso

```bash
./yalex_gen <archivo.yal> -o <output_base>
```

**Ejemplo:**
```bash
./yalex_gen examples/example.yal -o examples/lexer_output
```

Esto genera:
| Archivo | Descripción |
|---------|-------------|
| `examples/lexer_output.cpp` | Analizador léxico compilable |
| `examples/lexer_output_tree.dot` | Árbol de expresión (Graphviz) |
| `examples/lexer_output_dfa.dot` | AFD minimizado (Graphviz) |

---

## Compilar y Ejecutar el Analizador Generado

```bash
# Compilar el lexer generado
g++ -O2 -std=c++17 -o examples/lexer examples/lexer_output.cpp

# Ejecutar sobre un archivo de entrada
./examples/lexer examples/test_input.txt
```

---

## Visualizar el Árbol y el AFD (requiere Graphviz)

```bash
# Instalar Graphviz (si no está instalado)
sudo apt-get install graphviz

# Generar imágenes
dot -Tpng examples/lexer_output_tree.dot -o examples/expr_tree.png
dot -Tpng examples/lexer_output_dfa.dot  -o examples/dfa.png

# O ejecutar todo con:
make dot
```

---

## Estructura del Archivo YALex

```
(* comentarios *)

{ header_code }

let ident = regexp

rule entrypoint =
    regexp { action }
  | regexp { action }
  | ...

{ trailer_code }
```

### Expresiones Regulares Soportadas

| Sintaxis | Significado |
|----------|-------------|
| `'c'` | Carácter literal |
| `"abc"` | Cadena literal |
| `[' ' '\t']` | Conjunto de caracteres |
| `['a'-'z']` | Rango de caracteres |
| `[^...]` | Complemento de conjunto |
| `_` | Cualquier carácter |
| `eof` | Fin de entrada |
| `r*` | Kleene (0 o más) |
| `r+` | Positiva (1 o más) |
| `r?` | Opcional |
| `r1 r2` | Concatenación |
| `r1 \| r2` | Alternancia |
| `r1 # r2` | Diferencia |
| `let id = r` | Macro reutilizable |

### Ejemplo (.yal)

```
let digit  = ['0'-'9']
let letter = ['a'-'z' 'A'-'Z']

rule gettoken =
    [' ' '\t']+  { /* ignorar */ }
  | digit+       { std::cout << "INT(" << lxm << ")\n"; }
  | letter+      { std::cout << "ID(" << lxm << ")\n"; }
  | '+'          { std::cout << "PLUS\n"; }
```

---

## Algoritmos Implementados

1. **Construcción Directa de AFD** — Sin pasar por AFN intermedio.  
   Usa `firstpos`, `lastpos`, `followpos` del árbol de expresión.

2. **Minimización por Particiones** — Algoritmo de Hopcroft simplificado.  
   Agrupa estados con el mismo comportamiento de transición.

3. **Máximo lexema (Longest Match)** — El scanner siempre toma el token más largo posible.  
   En caso de empate, gana la regla definida primero (mayor prioridad = menor índice).

---

## Estructura de Archivos

```
yalex_gen/
├── src/
│   ├── main.cpp           # Orquestador de las 4 fases
│   ├── types.h            # Tipos compartidos (YALexSpec, DFA, etc.)
│   ├── yalex_parser.h/cpp # Módulo 1: Procesador de especificaciones
│   ├── regex_node.h/cpp   # Módulo 2: Nodos AST + cálculo de posiciones
│   ├── regex_parser.h/cpp # Módulo 2: Parser de expresiones regulares
│   ├── dfa_builder.h/cpp  # Módulo 3: Construcción directa + minimización
│   ├── code_gen.h/cpp     # Módulo 4: Generador de código C++
│   └── dot_gen.h/cpp      # Módulo extra: Visualización Graphviz
├── examples/
│   ├── example.yal        # Ejemplo de archivo YALex
│   └── test_input.txt     # Archivo de prueba para el lexer generado
├── Makefile
└── README.md
```

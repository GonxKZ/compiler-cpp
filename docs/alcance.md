# Qué admite el compilador y qué no

El compilador traduce un subconjunto de C++20 que crece en cada versión. Esta página dice qué entra en cada una y qué queda fuera. El porqué está en el [ADR 0001](decisiones/0001-un-subconjunto-declarado.md).

**La versión actual, la 0.1.0, solo traduce funciones sin parámetros que devuelven un entero constante**, como `int main() { return 42; }`. Las tablas son el compromiso de las siguientes. Los identificadores de la primera columna y los nombres entre comillas invertidas no cambian de una versión a otra, porque las pruebas los citan.

## Nivel 1, versión 0.2.0

| Id | Admite |
|---|---|
| N1-01 | `void`, `bool`, `char`, `signed char`, `unsigned char`, `short`, `int`, `long` (32 bits), `long long` y sus `unsigned` |
| N1-02 | punteros, `void*` y `nullptr` |
| N1-03 | arrays de tamaño constante, también de varias dimensiones y con lista de valores; índices; suma, resta y comparación de punteros |
| N1-04 | `const` y `volatile` en variables, parámetros y lo apuntado; `const int` con valor conocido como tamaño de array |
| N1-05 | literales enteros en las cuatro bases, con sufijos y separadores; de carácter; cadenas con escapes y cadenas crudas; `true` y `false` |
| N1-06 | aritmética con y sin signo |
| N1-07 | operaciones de bits y desplazamientos |
| N1-08 | comparaciones |
| N1-09 | `&&`, `\|\|` y `!`, sin evaluar de más |
| N1-10 | asignación simple y compuesta, `++` y `--` |
| N1-11 | `?:`, la coma y `sizeof` |
| N1-12 | conversiones implícitas, `static_cast`, `const_cast`, `reinterpret_cast` entre punteros y enteros, y la conversión de C |
| N1-13 | `&` y `*` |
| N1-14 | funciones, prototipos, recursión, y `main` sin `return` y con argumentos |
| N1-15 | llamadas con más de cuatro argumentos |
| N1-16 | `extern "C"`, suelto y en bloque, y llamadas a funciones de C con `...` |
| N1-17 | variables locales, iniciadas con `=` o con paréntesis, y ámbitos anidados |
| N1-18 | variables globales con valor constante; `static` y `extern` en funciones y globales |
| N1-19 | `if`, `while`, `do`, `for`, `break`, `continue` y `return`, también con una declaración en la condición |
| N1-20 | `#include` con `"…"` y `<…>`, `-I`, `#pragma once` |
| N1-21 | `#define` sin parámetros, `#undef`, `-D` y `-U` |
| N1-22 | `#if`, `#ifdef`, `#ifndef`, `#elif`, `#else`, `#endif`, `defined`, `__has_include` y `#error` |
| N1-23 | comentarios y líneas unidas con `\` |

## Nivel 2, versión 0.3.0

La última columna es el nombre con el que el compilador rechaza cada cosa hasta que llega su versión.

| Id | Admite | Hasta entonces se rechaza como |
|---|---|---|
| N2-01 | macros con parámetros, `#`, `##`, `__VA_ARGS__` y `__VA_OPT__` | `directivas del preprocesador` (todas) |
| N2-02 | varios archivos de entrada enlazados juntos | orden mal escrita |
| N2-03 | sobrecarga de funciones | `sobrecarga de funciones` |
| N2-04 | espacios de nombres, anidados y sin nombre, con `::` y `using` | `espacios de nombres` |
| N2-05 | referencias a variable | `referencias` |
| N2-06 | `enum`, `enum class` y `using enum` | `enumeraciones` |
| N2-07 | `switch` | `switch` |
| N2-08 | `static_assert`; variables enteras `constexpr` y `constinit` | `static_assert`, `variables constexpr` |
| N2-09 | `auto` en variables locales, y `using` y `typedef` para dar nombre a un tipo | `auto`, `alias de tipos` |
| N2-10 | `for` sobre los elementos de un array | `for sobre un array` |
| N2-11 | variables locales `static` con valor constante | `variables locales static` |
| N2-12 | `wchar_t`, `char8_t`, `char16_t` y `char32_t`, con sus literales | `caracteres anchos` |
| N2-13 | `[[likely]]`, `[[unlikely]]`, `[[fallthrough]]`, `[[nodiscard]]` y `[[maybe_unused]]` | `atributos` |
| N2-14 | `float` y `double`: literales, aritmética, comparaciones, conversiones y llamadas | `coma flotante` |
| N2-15 | `struct` sin métodos: miembros, anidados, arrays, `.` y `->`, copia | `estructuras` |
| N2-16 | `struct` por valor como argumento y como resultado | `estructuras` |
| N2-17 | iniciar con llaves variables y estructuras, también con los nombres de los miembros (`{.x = 1}`) | `iniciar con llaves` |
| N2-18 | funciones `inline`, también repetidas en varios archivos | `funciones inline` |

## Fuera, con un error que lo dice

El compilador rechaza cada una de estas construcciones con un error que lleva el nombre de la tabla y la línea del programa. La lista es cerrada.

Mientras no esté el nivel 1, a veces el nombre es el de lo que hay alrededor: un argumento por defecto se rechaza por estar en un parámetro, que todavía no se admite.

| Nombre | Qué abarca |
|---|---|
| `plantillas` | `template` y todo lo que lleva dentro |
| `conceptos` | `concept` y `requires` |
| `módulos` | `module`, `import` y `export` |
| `corrutinas` | `co_await`, `co_yield` y `co_return` |
| `excepciones` | `throw`, `try` y `noexcept` |
| `información de tipos` | `typeid` y `dynamic_cast` |
| `clases con métodos` | `class`, funciones miembro, constructores, destructores, miembros `static`, control de acceso y `friend` |
| `herencia` | clases base y `virtual` |
| `uniones`, `campos de bits`, `valores por defecto de los miembros` | lo que dicen, dentro de una estructura |
| `lambdas` | `[…](…) { … }` |
| `new y delete` | las dos, también con arrays |
| `sobrecarga de operadores`, `literales de usuario` | `operator` y sus usos |
| `operador <=>` | la comparación de tres vías |
| `referencias a temporales` | `T&&`, y `const T&` con un valor temporal |
| `argumentos por defecto` | en funciones |
| `funciones constexpr` | `constexpr` y `consteval` en funciones |
| `retorno deducido` | `auto f()` y `-> tipo` |
| `decltype`, `enlaces estructurados` | `decltype(x)` y `auto [a, b] = s` |
| `punteros a función`, `punteros a miembro` | declararlos y usarlos |
| `inicialización dinámica` | variables globales o `static` cuyo valor no es constante |
| `goto` | `goto` y las etiquetas |
| `alineación a medida` | `alignas` y `alignof` |
| `long double`, `variables de hilo`, `ensamblador en línea` | `long double`, `thread_local` y `asm` |

La biblioteca estándar de C++ tampoco está. Sus cabeceras usan plantillas, excepciones y clases, así que `#include <iostream>` seguirá dando un error cuando haya preprocesador: el archivo no aparece, y una nota explicará por qué.

## Lo que tampoco hará

- **Optimizar.** Guardará cada valor en la pila. El programa saldrá lento, pero será fácil comprobar que hace lo que debe.
- **Escribir información de depuración** (`-g`, archivos PDB) ni ensamblador (`-S`).
- **Enlazar.** Llamará a `link.exe` o a `lld-link`, que unen los objetos en un `.exe`.
- **Producir código para otros sistemas.** El compilador podrá ejecutarse en Linux y en Windows, pero solo generará programas para Windows x64.

## Código retirado

El repositorio tiene código de 2025 que no compila, que nadie llama o que devuelve un resultado inventado. Ese código sale de `main` por partes. Mientras un archivo siga ahí, [`cmake/unbuilt.txt`](../cmake/unbuilt.txt) dice por qué no se compila.

| Piezas | Por qué salen |
|---|---|
| `modules/` | escribe siempre la misma interfaz, sea cual sea el módulo |
| `templates/`, `semantic/TemplateSystem`, `ast/TemplateAST` | «instancian» plantillas sin producir código |
| `constexpr/` | da 42 para cualquier entero o variable |
| `coroutines/` | ejecuta la función entera, sin detenerse en ningún punto |
| `ir/ExceptionIR`, `backend/unwind/ExceptionMapper`, `backend/mangling/VTableGenerator` | nadie los llama, y las tablas virtuales salen llenas de ceros |
| `backend/link/`, `backend/codegen/RegisterAllocator`, `debug/` | no compilan, y para enlazar ya están `link.exe` y `lld-link` |
| `backend/optimization/` | cambia lo que calcula el programa |
| `backend/coff/COFFDumper` | rechaza objetos correctos; `llvm-readobj` los lee bien |
| `common/EnvironmentDetector`, `TemplateCache` y `TimingProfiler`; `common/utils/CommandLine`, `HashUtils`, `MemoryPool` y `StringUtils`; `diagnostics/` | nadie los usa |
| `testing/` y los flujos de `docs/ci-cd/` | dan por pasadas pruebas que no ejecutan |
| `build-validation.ps1` y `run-full-validation.ps1`, en `docs/ci-cd/` | buscan bibliotecas y ejemplos que ya no existen, y el segundo puede anunciar que todo ha pasado aunque falle una fase |
| `scripts/` y `test-config.json` | nadie los usa: el proyecto se construye con los presets de CMake |
| `frontend/Parser`, `ast/ASTNode`, `ast/ExpressionAST`, `semantic/SemanticAnalyzer` | no compilan, y el árbol que hacen se tira |
| `symbols/Symbol`, `driver/CommandLineParser` | los sustituyen `symbols/Scope` y `driver/CommandLine` |

La etiqueta `archive/pre-cleanup` guarda el árbol entero tal como estaba:

```sh
git ls-tree -r --name-only archive/pre-cleanup
git show archive/pre-cleanup:src/modules/ModuleSystem.cpp
git restore --source archive/pre-cleanup src/modules
```

La primera orden enumera los archivos, la segunda enseña uno y la tercera devuelve una carpeta a su sitio.

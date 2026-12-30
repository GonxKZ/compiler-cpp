# Arquitectura

El compilador es una cadena de fases. Cada una recibe lo que deja la anterior y lo pasa a otra forma: el texto se parte en tokens, que son sus palabras, números y signos; los tokens forman un árbol; el árbol se traduce a operaciones sencillas, y las operaciones, a los bytes de un objeto de Windows.

Esta página explica qué se entregan las fases, con el código delante. [alcance.md](alcance.md) dice qué parte de C++ admite cada versión, y el [ADR 0003](decisiones/0003-contratos-entre-las-fases.md), por qué los contratos son estos.

## El recorrido de un programa

![El recorrido de ret42.cpp: SourceManager entrega el texto a openUnit, que da tokens a analyze, que da el árbol a lower, que da la IR a codegen::generate, que da un MachineModule a coff::writeObject, cuyos bytes se escriben en ret42.obj. openUnit, analyze y lower avisan de sus errores a DiagnosticEngine.](diagramas/recorrido.svg)

Hoy la cadena llega hasta el final con un solo tipo de programa: funciones sin parámetros que devuelven un `int`, como `int main() { return 42; }`. Lo demás se rechaza con un error que lo nombra.

| Entrada | Recibe | Devuelve | Dónde está |
|---|---|---|---|
| `driver::readCommandLine` | los argumentos | las opciones | `src/driver/CommandLine.cpp` |
| `driver::openUnit` | la sesión y un archivo | un `TokenSource` | `src/driver/phases/Preprocess.cpp` |
| `driver::analyze` | un `TokenSource` y la sesión | el árbol, con el tipo de cada expresión | `src/driver/phases/Analyze.cpp` |
| `driver::lower` | el árbol y la sesión | un `IRModule` | `src/driver/phases/Generate.cpp` |
| `codegen::generate` | un `IRModule` | un `MachineModule` | `src/backend/codegen/CodeGenerator.cpp` |
| `coff::writeObject` | un `MachineModule` | los bytes del `.obj` | `src/backend/coff/ObjectWriter.cpp` |
| `mangling::linkName` | un nombre, sus espacios de nombres, su tipo y si es `extern "C"` | el nombre que va en el objeto | `src/backend/mangling/LinkName.cpp` |

El nombre y la firma de estas siete funciones no cambian mientras cada módulo crece por dentro. Así se puede escribir el preprocesador sin tocar el analizador, o el generador sin esperar a los dos.

Las fases comparten una `Session` (`include/compiler/driver/Session.h`), con las opciones, los textos, el motor de errores y los tipos. Hay una por cada ejecución y nada es global, de modo que una prueba puede montar la suya.

Dos opciones enseñan lo que devuelven `analyze` y `lower`:

```console
$ cpp20-compiler --emit-ast ret42.cpp
TranslationUnit
  Function main «int ()» <ret42.cpp:1:1-1:26>
    Compound <ret42.cpp:1:12-1:26>
      Return <ret42.cpp:1:14-1:24>
        Literal 42 «int» <ret42.cpp:1:21-1:23>
$ cpp20-compiler --emit-ir ret42.cpp
function main -> i32
  block 0:
    return 42:i32
```

## El texto y las posiciones

`SourceManager` lee los archivos y guarda su texto tal como está en el disco, sin la marca de UTF-8 si la lleva. Una posición es un archivo y un número de byte:

```cpp
struct SourceLocation {
    FileId file = 0;
    std::uint32_t offset = 0;
};
```

La línea y la columna se calculan solo cuando alguien las va a leer. Las dos cuentan desde 1, y la columna cuenta bytes, como la de Clang.

## Los errores

Todos salen por `DiagnosticEngine`, con el mismo formato:

```
prueba.cpp:1:23: error: se esperaba «;» [E2001]
int main() { return 42 }
                      ^
```

- El código entre corchetes dice qué fase habla: 1000 el lector, 2000 el analizador, 3000 la semántica, 8000 la generación y 9000 la orden. Cada módulo declara los suyos en su carpeta, en un archivo `…Diagnostics.h`.
- `unsupported()` escribe `característica no admitida: <nombre>`. Los nombres son los de [alcance.md](alcance.md); lo que aún falta del nivel 1 tiene uno provisional, como `variables` o `parámetros de función`.
- El motor añade detrás de cada error las notas de procedencia que le da `SourceManager`: desde dónde se incluyó el archivo y de qué macro sale el texto. Hoy no hay ninguna, porque falta el preprocesador.
- Un programa ajeno puede llevar caracteres que cambien lo que se ve en la terminal. Los de control salen con su número, como `<1B>`, y de una línea larguísima solo se enseña lo que rodea a la marca.
- Se enseñan 20 errores. Los demás solo se cuentan, y una línea final dice cuántos son.

## Los tokens

El analizador pide los tokens de uno en uno y no sabe quién se los da:

```cpp
class TokenSource {
public:
    // After the last one comes EndOfFile, as many times as somebody asks.
    virtual Token next() = 0;
};
```

Hoy el único `TokenSource` es el lector (`Lexer`). El preprocesador será otro, que lee de varios lectores.

```cpp
struct Token {
    TokenKind kind = TokenKind::EndOfFile;
    bool startsLine : 1 = false;                // only a `#` that does can start a directive
    bool followsSpace : 1 = false;              // or a comment, or the end of a line
    bool hasSplices : 1 = false;                // `\` and the end of a line in the middle of it
    bool isMalformed : 1 = false;               // an error has already said what is wrong with it
    std::uint32_t length = 0;                   // in the file, in bytes
    diagnostics::SourceLocation location = {};  // where it is written
    // Where an error about it goes. The same place, unless a macro brings it to another one.
    diagnostics::SourceLocation usedAt = {};
};
```

Un token no copia el texto: `spelling()` lo busca en `SourceManager`. `TokenKind` tiene ya todos los signos y las palabras de C++20.

Las dos posiciones solo son distintas en lo que sale de una macro: `location` está en su definición, y `usedAt`, donde el programa la usa. Los errores van a `usedAt`, y el árbol guarda esa misma. Con ella, `SourceManager` podrá decir en una nota de qué macro sale el texto cuando haya preprocesador.

El valor de un literal se calcula en un solo sitio, `readLiteral()`. El preprocesador y la semántica lo comparten para que `#if 0x10` y `return 0x10` no puedan decir cosas distintas.

## Los tipos

`TypeContext` es dueño de los tipos y no hace dos iguales. Para saber si dos tipos son el mismo se comparan los punteros.

```cpp
const Type* pointerTo(const Type* pointee);
const Type* arrayOf(const Type* element, std::optional<std::uint64_t> length);
const Type* function(const Type* result, std::vector<const Type*> parameters, bool isVariadic);
const Type* qualified(const Type* type, bool isConst, bool isVolatile);
```

Los tamaños los da `TargetInfo`, y son los de Windows x64 aunque el compilador se ejecute en Linux: `long` mide 4 bytes, un puntero, 8, y `wchar_t`, 2.

## El árbol

Hay tres jerarquías: expresiones, sentencias y declaraciones. Cada nodo es una estructura con un `kind`, que dice cuál es, y el trozo de texto del que sale. Todos viven en una arena de `TranslationUnit` y desaparecen a la vez.

El analizador deja las expresiones sin tipo. La semántica escribe el tipo de cada una y el valor de cada literal, y pone un nodo `ImplicitConversion` donde el programa convierte sin decirlo. En `int f() { return 'a'; }`:

```
Return <a.cpp:1:11-1:22>
  ImplicitConversion «int» <a.cpp:1:18-1:21>
    Literal 97 «char» <a.cpp:1:18-1:21>
```

Así, la fase siguiente no decide nada sobre tipos: traduce lo que lee.

Si el analizador encuentra errores, la semántica no se ejecuta. Al árbol le faltaría lo que se ha rechazado, y saldrían errores que no son del programa.

## La representación intermedia

La IR es el programa sin nada de C++: una función es una lista de bloques, y un bloque, una lista de instrucciones que se ejecutan en orden.

- Cada valor se asigna una sola vez. Las variables, que sí cambian, viven en memoria: `Alloca` les reserva sitio, y `Load` y `Store` las leen y las escriben.
- El signo está en la operación (`SignedDivide`, `UnsignedDivide`) y no en el tipo, que solo dice cuánto ocupa el valor.
- Todo bloque acaba en un salto o en un retorno.

`ir::verify()` comprueba las tres reglas y los operandos de cada instrucción. El generador la llama siempre antes de empezar: un fallo de la fase anterior se descubre ahí, y no en el programa que sale.

Quien convierte el árbol en IR es `lowering`. Cuando la semántica acepta algo que la IR todavía no sabe decir, contesta `todavía no se genera código para <construcción>`, con su línea.

## El código máquina y el objeto

El generador entrega un `MachineModule` (`include/compiler/backend/MachineModule.h`), que tiene ya los campos que harán falta después: relocalizaciones, datos, símbolos de otros objetos y operaciones de desenrollado.

```cpp
struct MachineFunction {
    std::string name;
    std::vector<std::uint8_t> code;
    std::uint32_t alignment = 16;
    std::uint32_t prologSize = 0;
    std::vector<Relocation> relocations;
    std::vector<UnwindOperation> unwindOperations;  // in the order in which they run
    bool isExternal = true;                         // other objects can use it
    bool mayRepeat = false;  // several objects can have it, and the linker keeps one (COMDAT)
};
```

Una relocalización son bytes que solo puede rellenar el enlazador, porque es él quien decide dónde queda cada función. Las operaciones de desenrollado son lo que Windows deshace para salir de una función a medias.

La función que devuelve 42 ocupa seis bytes, `B8 2A 00 00 00 C3`: `mov eax, 42` y `ret`. No reserva pila ni cambia registros que otros usen, y por eso no necesita tabla de desenrollado.

`coff::writeObject` coloca las funciones en `.text` y escribe los símbolos. El objeto no lleva fecha ni rutas, así que el mismo programa da siempre los mismos bytes. Rechaza lo que aún no sabe escribir: datos, funciones que puedan repetirse en otros objetos y tablas de desenrollado.

## Cuando algo no sale

| Termina con | Qué ha pasado |
|---|---|
| 0 | todo ha ido bien |
| 1 | el programa tiene errores o no se puede leer |
| 2 | la orden está mal escrita |
| 3 | el compilador no puede acabar: falta una fase, no puede escribir el resultado o ha fallado él |

El objeto se escribe en un archivo temporal de la misma carpeta y cambia de nombre al final. Si el código no es 0, no aparece ningún objeto y el que hubiera sigue igual.

Una fase que recibe un nodo o una operación que no conoce lanza `InternalError`. El driver lo recoge, dice que el error es del compilador y termina con 3. Callar no es una opción, porque el programa que saliera haría otra cosa.

## Límites

| Límite | Valor |
|---|---|
| tamaño de un archivo | 256 MB |
| bloques y paréntesis unos dentro de otros | 256 |
| archivos de respuesta (`@archivo`) en una orden | 200 |
| errores que se enseñan | 20 |

Pasarse de los tres primeros es un error normal, no una caída.

## Dónde está cada cosa

Cada módulo es una biblioteca con su carpeta en `src/`, sus cabeceras en `include/compiler/` y sus pruebas en `tests/<módulo>/`. Su `CMakeLists.txt` dice de cuáles depende.

| Carpeta | Qué hay |
|---|---|
| `common/utils` | archivos, UTF-8 y `InternalError` |
| `common/diagnostics` | textos, posiciones y errores |
| `types` | los tipos y sus tamaños |
| `frontend/lexer` | tokens y literales |
| `frontend/preprocessor` | las opciones `-I`, `-D` y `-U`; el preprocesador todavía no está |
| `frontend/parser` | de tokens a árbol |
| `ast` | los nodos del árbol y cómo se enseña |
| `symbols` | los nombres que declara cada parte del programa |
| `semantic` | tipos, conversiones y errores que la gramática no ve |
| `ir` | la IR, quien la construye, quien la comprueba y cómo se enseña |
| `lowering` | de árbol a IR |
| `backend` | `MachineModule.h` |
| `backend/codegen` | de IR a instrucciones |
| `backend/mangling` | el nombre de cada función en el objeto |
| `backend/abi`, `backend/frame` | la convención de llamada y el marco de pila; el generador todavía no las usa |
| `backend/unwind` | si una función necesita tabla de desenrollado |
| `backend/coff` | de `MachineModule` a bytes |
| `driver` | la orden, la sesión y una función por fase |

## Lo que falta

`-E` y la orden sin `-c` terminan con 3, porque no hay preprocesador ni se llama al enlazador. Los nombres del objeto son los del programa, sin decorar, así que todavía no enlaza con funciones de C++ compiladas por MSVC. Lo que entra en la versión siguiente está en el [nivel 1](alcance.md#nivel-1-versión-020).

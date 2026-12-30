# Las pruebas con programas

A este compilador se le juzga con programas de C++ enteros. Nadie escribe a mano lo que tiene que salir: lo calcula Clang, que también sabe producir programas para Windows x64, y lo confirma `cl.exe`, el compilador de Microsoft, en el CI. Así, un fallo de este compilador no puede acabar en la respuesta que se da por buena.

| Carpeta | Qué hay |
|---|---|
| `tests/programs/` | programas correctos, con lo que escriben y el código con el que terminan |
| `tests/errors/` | programas incorrectos, con el sitio de cada error |
| `tests/unsupported/` | programas que C++20 admite y este compilador no, con el nombre de lo que tiene que rechazar |
| `tests/harness/` | los guiones de Python que compilan, enlazan, ejecutan y comparan, y sus propias pruebas |
| `runtime/` | lo que hace falta para enlazar sin Visual Studio: el código que arranca un programa y las funciones que tienen `msvcrt.dll` y `kernel32.dll` |
| `tools/wine/` | una imagen de Docker que ejecuta en Linux los programas de Windows |

## Pasarlas

`ctest` las pasa con las demás. Cada grupo tiene su etiqueta:

| Etiqueta | Qué comprueba |
|---|---|
| `programs` | que este compilador acierte con `tests/programs/`, y que cada fila de [Qué admite el compilador](alcance.md) tenga al menos un programa |
| `errors` | que este compilador rechace lo que hay en `tests/errors/` y en `tests/unsupported/`, con el error que toca |
| `reference` | que Clang y, en Windows, `cl.exe` hagan lo que dicen los programas. No depende de este compilador |

```sh
ctest --preset dev --label-regex '^reference$'
```

Con el proyecto ya construido, `run.py` hace lo mismo con los programas y el compilador que se le digan:

```sh
python3 tests/harness/run.py programs
python3 tests/harness/run.py programs factorial --with clang
python3 tests/harness/run.py errors missing_semicolon --with clang
```

`--with` admite `cl`, en Windows, y `ubsan`, que es Clang con UndefinedBehaviorSanitizer: el programa se para si hace algo que C++ no define. Sin `--with`, se prueba este compilador. Con `--keep carpeta`, los objetos y los `.exe` se quedan en esa carpeta.

Los guiones necesitan Python 3.12. Para enlazar en Linux hacen falta también `clang` y `lld-link`, de LLVM. Si falta alguno, las pruebas que lo usan se saltan y `cmake` dice cuál es.

### Ejecutar los programas en Linux

Un `.exe` necesita Windows o Wine. Sin ninguno de los dos, las pruebas compilan y enlazan los programas, y avisan de que no los han ejecutado. La imagen de `tools/wine/` los ejecuta sin red, sin privilegios, con 1 GB de memoria y sin ver ninguna carpeta del ordenador:

```sh
docker build --tag compiler-cpp-wine tools/wine
cmake --preset dev -D WINE="$PWD/tools/wine/run.sh"
cmake --build --preset dev
ctest --preset dev --label-regex '^reference$'
```

`tools/wine/run.sh programa.exe argumento` ejecuta uno cualquiera. Si el sistema tiene su propio Wine, `cmake` lo encuentra y no hace falta la imagen, pero entonces los programas se ejecutan sin aislar.

## La cabecera de un programa

Un programa es un archivo `.cpp`, o una carpeta con un `main.cpp`: los demás `.cpp` de la carpeta se compilan aparte y se enlazan con él. El comentario con el que empieza dice qué prueba y qué tiene que pasar:

```cpp
// Dividing negative numbers truncates toward zero.
//
// rows: N1-06, N1-12
// options: -D LIMIT=10 -I include
// arguments: one "two words"
// exit: 3
// output:
//   -7 / 2 = -3
```

- `rows` son las filas de [Qué admite el compilador](alcance.md) que usa. Es el único campo obligatorio.
- `options` son las opciones con las que se compila: `-D`, `-U` e `-I`, con un espacio delante del valor. Las carpetas de `-I` parten de la del programa.
- `arguments` es lo que recibe `main`.
- `exit` es el código con el que termina, de 0 a 255. Si no está, es 0.
- `output` es lo que escribe, y va al final. Si no está, no escribe nada.

En `tests/errors/`, la cabecera tiene una línea por error, con la línea y la columna donde Clang lo ve. La columna se cuenta en bytes, desde 1. Detrás pueden ir el código y el texto que le da este compilador. Si el error está en un archivo incluido, el nombre va delante, como en `broken.h:2:5`:

```cpp
// error: 5:12 [E3001] «y» no está declarado
```

Este compilador tiene que dar esos errores y ninguno más. Si en ese sitio dice que algo no se admite, no ha visto el fallo, y no cuenta. De Clang se cuenta solo el primero de cada sitio, porque a menudo dice dos cosas del mismo fallo. A `cl.exe` solo se le pide que rechace el programa, porque ve algunos errores en otra línea.

En `tests/unsupported/` están la línea y el [nombre de la tabla](alcance.md#fuera-con-un-error-que-lo-dice):

```cpp
// unsupported: 5 [E2001] plantillas
```

Aquí este compilador puede dar también otros errores, porque algunos programas necesitan más de una cosa que queda fuera: una corrutina, por ejemplo, no se puede escribir sin plantillas.

## Añadir un programa

1. Escribe el programa con una cabecera que diga qué prueba y sus `rows`. Que pruebe una sola cosa, y que su nombre diga cuál.
2. Deja que Clang escriba lo que falta. Con `programs` hay que poder ejecutarlo, en Windows o con Wine:

   ```sh
   python3 tests/harness/run.py programs nombre --with clang --update
   ```

3. Lee lo que ha escrito. Clang acierta con lo que el programa dice, que puede no ser lo que querías decir.
4. Comprueba que no depende de nada indefinido con `--with ubsan`. Tampoco puede depender del orden en que se evalúan los argumentos de una llamada, que cada compilador elige y ninguna herramienta señala siempre.
5. Si este compilador todavía no puede con él, apunta su nombre en `pending.txt`.

En `tests/errors/` se hace igual, con `errors` y una línea `// error: 1:1` que Clang corregirá. En `tests/unsupported/` no hay nada que calcular: basta con que Clang acepte el programa.

Los programas escriben con `extern "C" int printf(const char*, ...);` y no incluyen ninguna cabecera, porque la biblioteca estándar queda fuera. Ninguna línea de su salida puede acabar en un espacio: los editores los quitan, y la prueba fallaría. Unos pocos llevan `// clang-format off`, porque el formato cambiaría justo lo que prueban.

## Los que todavía no salen

El `pending.txt` de cada carpeta tiene los programas con los que este compilador aún no acierta. Uno que está en la lista y falla no rompe nada. Si empieza a salir bien, la prueba avisa para que se quite; el aviso se ve con `run.py` o con `ctest --verbose`. Uno que no está en la lista y falla hace fallar la prueba.

## Programas al azar

`random_programs.py` escribe programas que nadie ha pensado. Usan lo que admite la versión 0.2.0 e imprimen todo lo que calculan. Dos compiladores que los entienden igual escriben lo mismo:

```sh
python3 tests/harness/random_programs.py 42
python3 tests/harness/random_programs.py 1 200 --with ubsan cl
```

La primera orden escribe el programa 42, que es siempre el mismo en cualquier ordenador. La segunda compila y ejecuta los doscientos primeros con los dos compiladores; las pruebas hacen lo mismo en Windows. Si uno sale distinto, se ven su número y el programa entero, para repetirlo.

Ninguno hace nada indefinido. Mientras escribe una expresión, el generador sabe entre qué valores puede estar. Si una suma se puede desbordar, un divisor puede ser cero o un índice se puede salir del array, cambia los operandos hasta que eso no pueda ocurrir.

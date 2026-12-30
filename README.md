# Compilador de C++20 para Windows x64

[![CI](https://github.com/GonxKZ/compiler-cpp/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/GonxKZ/compiler-cpp/actions/workflows/ci.yml?query=branch%3Amain)

Un compilador de un subconjunto de C++20, escrito desde cero, que produce código para Windows de 64 bits.

**Hoy solo traduce funciones sin parámetros que devuelven un entero**, como `int main() { return 42; }`. Con ese programa recorre todas las fases y escribe un objeto que `link.exe` enlaza y Windows ejecuta. Lo demás lo rechaza con un error que dice qué es y dónde está:

```console
$ cpp20-compiler -c suma.cpp
suma.cpp:1:10: error: característica no admitida: parámetros de función [E2002]
int suma(int a, int b) {
         ^
```

La versión 0.2.0 traerá parámetros, variables, punteros y control de flujo. [Qué admite](docs/alcance.md) enumera lo que entra en cada versión y lo que queda fuera: entre otras cosas, las plantillas, las clases con métodos, las excepciones, los módulos y las corrutinas.

## Qué hay hecho

| Pieza | Hoy |
|---|---|
| Línea de órdenes (`src/driver`) | lee las opciones y los archivos de respuesta (`@archivo`), y dice qué está mal en la orden |
| Errores (`src/common/diagnostics`) | salen con archivo, línea, columna y código, y una marca debajo del texto |
| Lector (`src/frontend/lexer`) | reconoce todos los signos y las palabras de C++20, y calcula el valor de los enteros, los caracteres y las cadenas corrientes |
| Tipos (`src/types`) | los de la versión 0.2.0, con los tamaños que tienen en Windows |
| Analizador, comprobación de tipos y generador | solo funciones sin parámetros que devuelven un entero |
| Escritor de objetos (`src/backend/coff`) | escribe funciones, símbolos y relocalizaciones; faltan los datos y las tablas de desenrollado |
| Convención de llamada de Windows x64 (`src/backend/abi` y `frame`) | dice en qué registro viaja cada entero o puntero y cuánta pila reserva una función; el generador todavía no la usa |
| Preprocesador y llamada al enlazador | no están: sin `-c`, o con `-E`, el compilador termina con 3 |

Queda código de 2025 que no funciona y no se compila. [`cmake/unbuilt.txt`](cmake/unbuilt.txt) dice qué le pasa a cada archivo.

## Cómo se construye

Hacen falta CMake 3.25, Ninja y un compilador de C++20. Está probado en Linux con GCC 15.2 y Clang 21.1, y en Windows con MSVC 19.52, desde una consola de desarrollador de Visual Studio para x64.

```sh
git clone https://github.com/GonxKZ/compiler-cpp.git
cd compiler-cpp
cmake --workflow --preset dev
build/dev/bin/cpp20-compiler --help
```

La tercera orden configura el proyecto, lo compila y pasa las pruebas. Las pruebas necesitan GoogleTest y GoogleMock: usa los del sistema, si están instalados los dos (en Ubuntu, `libgtest-dev` y `libgmock-dev`), o descarga la versión 1.18.0 y comprueba su huella. Para compilar con Clang, borra `build/dev` y pon `CXX=clang++` delante de la orden.

`--preset asan`, solo en Linux, hace lo mismo con AddressSanitizer y UndefinedBehaviorSanitizer, que paran el programa si usa mal la memoria o hace algo que C++ no define. `--preset release` construye la versión que se instala:

```sh
cmake --workflow --preset release
cmake --install build/release --prefix "$HOME/.local"
```

La instalación copia `bin/cpp20-compiler`, la licencia y este archivo.

## Compilar un programa

En Windows, desde la misma consola de desarrollador:

```bat
echo int main() { return 42; } > ret42.cpp
build\dev\bin\cpp20-compiler -c ret42.cpp
link /entry:main /subsystem:console /nodefaultlib ret42.obj
ret42
echo %ERRORLEVEL%
```

La última orden enseña el número que ha devuelto el programa. `/entry:main` hace que empiece en `main`, sin pasar antes por la biblioteca de C, que aquí no hace falta.

En Linux se puede enlazar el mismo objeto con `lld-link`, que en Ubuntu está en el paquete `lld`:

```sh
echo 'int main() { return 42; }' > ret42.cpp
build/dev/bin/cpp20-compiler -c ret42.cpp
lld-link /entry:main /subsystem:console /nodefaultlib ret42.obj
```

El resultado, `ret42.exe`, sigue siendo un programa de Windows.

`cpp20-compiler --help` enumera las demás opciones. Con `--emit-ast` y `--emit-ir` enseña cómo ha entendido el programa.

## Más información

- [La arquitectura](docs/arquitectura.md) sigue un programa por todas las fases, del texto al objeto.
- [La documentación](docs/README.md) reúne también lo que admite cada versión y las decisiones técnicas, como la de no usar LLVM.
- [CONTRIBUTING.md](CONTRIBUTING.md) dice cómo se comprueba un cambio antes de subirlo.
- [SECURITY.md](SECURITY.md) dice cómo avisar en privado de un fallo de seguridad.

## Licencia

MIT. Copyright (c) 2025 Gonzalo García Lama. El texto completo está en [LICENSE](LICENSE).

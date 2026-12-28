# Compilador de C++20 para Windows x64

[![CI](https://github.com/GonxKZ/compiler-cpp/actions/workflows/ci.yml/badge.svg?branch=main)](https://github.com/GonxKZ/compiler-cpp/actions/workflows/ci.yml?query=branch%3Amain)

Un compilador de un subconjunto de C++20, escrito desde cero, que producirá programas para Windows de 64 bits.

**Todavía no compila ningún programa.** La versión 0.1.0 lee la orden y los archivos, dice qué fase falta y no escribe nada:

```console
$ cpp20-compiler -c hola.cpp
Error: este compilador todavía no sabe compilar (-c)
$ echo $?
3
```

La primera versión que llegará a un `.exe` es la 0.2.0, con funciones, enteros, punteros y control de flujo. [Qué admite](docs/alcance.md) enumera lo que entra en cada versión y lo que queda fuera: entre otras cosas, las plantillas, las clases con métodos, las excepciones, los módulos y las corrutinas.

## Qué hay hecho

| Pieza | Hoy |
|---|---|
| Línea de órdenes (`src/driver`) | lee las opciones y los archivos de respuesta (`@archivo`), y dice qué está mal en la orden |
| Convención de llamada de Windows x64 (`src/backend/abi` y `frame`) | dice en qué registro viaja cada entero o puntero y cuánta pila reserva una función; a los `float` y `double` todavía no les da registro |
| Lectura de archivos (`src/common/diagnostics`) | carga los archivos y sabe en qué línea y columna está cada carácter |
| Tipos, símbolos, representación intermedia, escritor de objetos y utilidades de texto y archivos | compilan, pero no tienen pruebas ni están conectados |
| Preprocesador, analizador, generador de código y lo demás | hay código de 2025 que no funciona y no se compila; [`cmake/unbuilt.txt`](cmake/unbuilt.txt) dice qué le pasa a cada archivo |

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

## Más información

- [La documentación](docs/README.md) explica qué admite cada versión y las decisiones técnicas, como la de no usar LLVM.
- [CONTRIBUTING.md](CONTRIBUTING.md) dice cómo se comprueba un cambio antes de subirlo.
- [SECURITY.md](SECURITY.md) dice cómo avisar en privado de un fallo de seguridad.

## Licencia

MIT. Copyright (c) 2025 Gonzalo García Lama. El texto completo está en [LICENSE](LICENSE).

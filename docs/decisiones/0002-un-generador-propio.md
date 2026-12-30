# ADR 0002: un generador de código propio, sin LLVM

Estado: aceptado, 28 de diciembre de 2026.

## Contexto

Un compilador necesita una pieza que convierta el programa ya analizado en instrucciones del procesador. El repositorio decía dos cosas a la vez: el README anunciaba LLVM, una biblioteca que hace ese trabajo, y el plan de 2025, un generador «desde cero» con LLVM para más adelante. CMake exigía LLVM para configurar el proyecto, aunque ningún archivo incluye una de sus cabeceras.

El repositorio ya tiene los dos extremos de un generador propio, aunque sin terminar: una representación intermedia, que describe el programa con operaciones sencillas (`src/ir`), y un escritor de objetos COFF, el formato que entienden los enlazadores de Windows (`src/backend/coff`).

## Decisión

El proyecto escribe su generador: traduce la representación intermedia a instrucciones x64 y las guarda en un objeto COFF. LLVM deja de ser una dependencia. Sus herramientas (Clang, `llvm-readobj` y `lld-link`) quedan como árbitros en las pruebas y como enlazador, no como piezas del compilador.

## Consecuencias

- Para construir el compilador bastan CMake, Ninja y un compilador de C++20.
- Hay que escribir lo que LLVM daría hecho: codificar instrucciones, decidir dónde vive cada valor y describir la pila para las excepciones de Windows.
- Los programas salen lentos, porque cada valor vive en la pila y nadie optimiza. A cambio, el código que se genera se puede seguir a mano.
- La representación intermedia separa las dos mitades. El generador se prueba con funciones construidas a mano, sin esperar al analizador, y LLVM puede entrar detrás de ella más adelante sin tocar el resto.

## Alternativas descartadas

- **LLVM desde el principio.** Ahorra el generador, las tablas de desenrollado y la optimización. No ahorra lo que depende de C++ y de MSVC: los nombres decorados, la disposición de las estructuras y el paso del árbol a la representación intermedia. Además, construir el proyecto exigiría sus bibliotecas: 226 archivos y 351 MB en Ubuntu 26.04 con LLVM 21.1.8.
- **Un enlazador propio.** `link.exe` y `lld-link` son gratuitos y ya resuelven las bibliotecas de Windows.

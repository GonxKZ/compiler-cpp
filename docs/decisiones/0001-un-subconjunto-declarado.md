# ADR 0001: un subconjunto declarado de C++20

Estado: aceptado, 28 de diciembre de 2026.

## Contexto

El README de 2025 anunciaba un compilador de C++20 completo. En diciembre de 2026 el proyecto no se podía configurar, 37 de sus 82 archivos `.cpp` no compilaban y el ejecutable daba por bueno cualquier texto: no escribía nada y terminaba con 0.

Un compilador de C++20 completo tarda mucho en poder enseñar algo. Hasta el saludo con `std::cout` obliga a leer cabeceras que usan a la vez plantillas, excepciones, herencia virtual e información de tipos. El plan de 2025 calculaba de 34 a 42 semanas a jornada completa, y contaba como terminadas cinco capas que no funcionaban.

## Decisión

El compilador admite una lista cerrada de construcciones, la de [alcance.md](../alcance.md), y las lleva hasta el final: del texto a un `.exe` que se ejecuta.

1. Cada versión añade filas a la lista. Una fila entra cuando hay un programa de prueba que la usa y su resultado coincide con el de otro compilador.
2. Lo que no está en la lista se rechaza con un error que lo nombra. El compilador nunca acepta algo que no sabe traducir.
3. Si falta una fase, el compilador lo dice y termina con un código distinto de 0.

## El orden

Del plan de 2025 se conserva una idea: el trabajo va por capas, cada una garantiza algo que la siguiente da por hecho, y ninguna está terminada hasta que lo confirma una herramienta ajena al proyecto. `link.exe` hace de árbitro: si rechaza un objeto, el objeto está mal.

| Capa | Qué garantiza | Cuándo está terminada |
|---|---|---|
| 0. Convención de llamada | dónde viaja cada argumento y cuánta pila reserva una función en Windows x64 | las pruebas citan la regla de Microsoft y Clang coincide para el mismo destino |
| 1. Objetos COFF | un `.obj` bien formado, con sus símbolos y las direcciones que el enlazador debe rellenar | `dumpbin` y `llvm-readobj` lo leen, `link.exe` lo enlaza y el `.exe` se ejecuta |
| 2. Tablas de desenrollado | que Windows pueda recorrer la pila a través de cualquier función | una excepción la atraviesa y los registros conservan su valor |
| 3. Nombres decorados y disposición de las estructuras | que un objeto de este compilador enlace con uno de MSVC | los nombres, los tamaños y los desplazamientos son los de `cl.exe` |
| 4. Lectura de C++ | el paso del texto al árbol del programa, con sus `#include` y sus macros | compila programas enteros y cada error lleva la línea y la columna exactas |
| 5. Plantillas y conceptos (*) | que una plantilla produzca código para cada tipo con el que se usa | elige la misma sobrecarga que otro compilador y dice qué restricción no se cumple |
| 6. Cálculo al compilar | el valor de las expresiones constantes | los valores coinciden con los de otro compilador |
| 7. Módulos (*) | que un archivo use lo que otro exporta | al cambiar un módulo solo se vuelve a compilar lo que depende de él |
| 8. Corrutinas (*) | que una función se detenga y siga después donde estaba | dos corrutinas se alternan y no pierden memoria |

(*) Fuera de las versiones previstas.

Lo que cambia es el recorrido. El plan antiguo terminaba una capa antes de empezar la siguiente, y así ninguna llegó a un programa que se ejecutara. Ahora cada versión atraviesa todas las capas que necesita, primero con pocas construcciones y después con más.

## Consecuencias

- La 0.2.0 no podrá compilar un programa que incluya una cabecera de la biblioteca estándar. Los programas declaran lo que usan de C con `extern "C"`.
- Se podrá saber si una versión está terminada: la lista lo dice y las pruebas la leerán.
- El código de plantillas, `constexpr`, módulos y corrutinas que había sale de `main`, porque no traducía nada. [alcance.md](../alcance.md#código-retirado) explica cómo recuperarlo.

## Alternativas descartadas

- **Mantener la promesa de C++20 completo.** Aplaza a un futuro sin fecha el primer programa que se pueda ejecutar.
- **Leer C++ con las bibliotecas de Clang.** Daría C++20 entero, pero la parte de C++ la haría Clang, y el proyecto trata de escribirla.
- **Arreglar los archivos uno a uno hasta que compilen.** A 34 de los 37 les faltan clases o funciones, no una cabecera. El resultado compilaría y seguiría sin traducir un programa.

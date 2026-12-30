# ADR 0003: contratos fijos entre las fases

Estado: aceptado, 30 de diciembre de 2026.

## Contexto

Las piezas de 2025 se escribieron por separado y no encajaban. El lector tiraba los espacios que el preprocesador necesita. Al árbol le faltaban 19 de los 40 tipos de nodo que usaba el resto del código. El generador no producía nada para 22 de las 35 operaciones de la representación intermedia, y no lo decía.

La versión 0.2.0 son seis cambios que se hacen a la vez: el preprocesador, el analizador, los nombres de MSVC, el generador, las tablas de desenrollado y la línea de órdenes con el enlazador. Si cada uno decide lo que entrega al siguiente, volverá a pasar lo mismo.

## Decisión

Antes que nada, un programa pequeño recorre todas las fases: `int main() { return 42; }`. El código que lo consigue fija lo que se entregan. [arquitectura.md](../arquitectura.md#el-recorrido-de-un-programa) enumera las siete funciones cuyo nombre y firma no cambian; cada módulo crece detrás de la suya.

Las reglas que las acompañan:

1. **Los tokens se piden de uno en uno.** El analizador llama a `TokenSource::next()` y no sabe si el token viene de un archivo o de una macro.
2. **El árbol lo dice todo sobre los tipos.** Cada expresión lleva el suyo, y una conversión que el programa no escribe es un nodo más. Quien traduce el árbol no necesita conocer las reglas de C++.
3. **En la representación intermedia, el signo está en la operación y las variables, en la memoria.** El generador puede guardar cada valor en la pila, como decidió el [ADR 0002](0002-un-generador-propio.md), sin repartir registros ni juntar los valores que llegan por dos caminos.
4. **Hay un comprobador en medio.** `ir::verify()` se ejecuta siempre antes de generar, para que un fallo se vea en la fase que lo comete.
5. **`MachineModule` nace completo.** Tiene ya relocalizaciones, datos y operaciones de desenrollado, aunque el primer programa no use ninguna. Añadirlos después obligaría a tocar tres módulos a la vez.
6. **Nada se acepta en silencio.** Un nodo o una operación que una fase no conoce es un error interno. La excepción es el paso del árbol a la representación intermedia, que dice `todavía no se genera código para <construcción>`: durante la 0.2.0 el analizador irá por delante del generador, y eso no es una avería.
7. **Cada módulo declara sus errores**, con un rango de números por fase. Dos cambios simultáneos no editan la misma lista.

## Consecuencias

- Cada módulo se prueba solo: el generador, con funciones construidas a mano; el analizador, sin preprocesador.
- Hay campos que todavía no rellena nadie. El escritor de objetos rechaza los que no sabe escribir, en lugar de saltárselos.
- Cambiar una de las siete firmas obliga a ponerse de acuerdo con quien esté al otro lado.

## Alternativas descartadas

- **Arreglar el lector y el analizador de 2025.** Los contratos habrían sido los de ese código, que no llegaba a producir un programa.
- **Pasar una lista con todos los tokens.** Es más sencillo, pero el programa entero, con sus macros ya desarrolladas, tendría que caber en memoria antes de dar el primer error.
- **Guardar en cada token el valor de su literal.** Todos los tokens ocuparían más, y casi ninguno es un literal. `readLiteral()` lo calcula cuando hace falta, y es la misma para el preprocesador y para la semántica.
- **Traducir directamente del árbol a instrucciones.** Para el primer programa bastaría. Para los siguientes, el generador tendría que conocer las reglas de C++ y no se podría probar sin el analizador.

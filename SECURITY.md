# Seguridad

## Cómo avisar

Con el [formulario privado de GitHub](https://github.com/GonxKZ/compiler-cpp/security/advisories/new), que solo ve quien mantiene el proyecto. No abras un issue: es público.

Cuenta qué orden y qué archivo lo provocan, qué pasa, en qué sistema y con qué versión (`cpp20-compiler --version` o el commit).

## Qué es un fallo de seguridad aquí

El compilador lee archivos que puede haber escrito otra persona. Es un fallo de seguridad que uno de ellos, también si es un archivo de respuesta (`@archivo`), consiga que el programa:

- lea o escriba fuera de la memoria que le corresponde;
- lea o escriba archivos que la orden no pide;
- ejecute algo.

También lo es cualquier cosa que permita cambiar lo que se publica: los flujos de GitHub, las dependencias o los paquetes.

Que el compilador rechace un programa correcto, acepte uno equivocado o termine con un error interno es un fallo corriente y va en un [issue](https://github.com/GonxKZ/compiler-cpp/issues).

## Versiones

Todavía no se ha publicado ninguna: los arreglos van a `main`. Cuando las haya, los recibirá solo la última.

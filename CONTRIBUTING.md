# Cómo contribuir

## Qué hace falta

Lo que pide el [README](README.md#cómo-se-construye) para construir el proyecto. Con eso ya se compila y se pasan las pruebas. Además:

| Para | Programa |
|---|---|
| comprobar el código | [uv](https://docs.astral.sh/uv/getting-started/installation/). Instala en `tools/.venv` clang-format 21, clang-tidy 21, Ruff, Pyright, gcovr y zizmor, en las versiones exactas de `tools/uv.lock` |
| las pruebas que comparen con LLVM; todavía no hay ninguna | `lld` y `llvm`, versión 21. En Ubuntu, `lld-21` y `llvm-21` |
| comprobar los enlaces entre documentos | Docker |

Si falta un programa que una prueba necesita, esa prueba se salta, y `cmake` dice cuál falta. En el CI no puede faltar ninguno: la opción `CPP20_COMPILER_REQUIRE_TOOLS` para la configuración.

## Antes de subir un cambio

```sh
cmake --workflow --preset dev
cmake --workflow --preset asan
uv run --project tools tools/lint.py
```

1. Compila, con los avisos como errores, y pasa las pruebas.
2. Lo mismo con AddressSanitizer y UndefinedBehaviorSanitizer. Solo funciona en Linux.
3. Comprueba el formato y pasa clang-tidy en todo lo que se compila, y Ruff y Pyright en los guiones de Python.

clang-tidy es lo que más tarda. Con `--since`, `tools/lint.py` analiza solo lo que ha cambiado desde un commit y lo que lo incluye. Con `--fix`, corrige el formato en lugar de señalarlo:

```sh
uv run --project tools tools/lint.py --since origin/main
uv run --project tools tools/lint.py --fix
```

clang-tidy solo sabe analizar lo que se compila, y las pruebas con datos al azar solo se compilan con Clang. Cuando haya alguna, `tools/lint.py` fallará si `build/dev` está configurado con otro compilador.

Si el cambio toca documentos, esta orden busca enlaces internos rotos con el mismo programa que el CI:

```sh
docker run --rm --volume "$PWD:/repo:ro" --workdir /repo lycheeverse/lychee:0.24.2 \
    --offline --include-fragments --no-progress README.md CONTRIBUTING.md docs
```

## Cómo se presenta un cambio

- Cada cambio va en su rama, con un nombre como `fix/response-file-limit`, y entra en `main` por un pull request.
- Los commits, los comentarios nuevos del código, el `CHANGELOG` y los pull requests se escriben en inglés; la documentación, en español.
- El título de cada commit sigue [Conventional Commits](https://www.conventionalcommits.org/en/v1.0.0/) y empieza por `feat`, `fix`, `refactor`, `perf`, `test`, `docs`, `build`, `ci`, `chore`, `security` o `style`.
- El pull request dice qué fallaba, qué se ha descartado y cómo se ha probado, con las órdenes y lo que han contestado.
- Si lo nota quien usa el programa, se apunta en la sección «Unreleased» de [CHANGELOG.md](CHANGELOG.md).

Un commit que solo cambia el formato se apunta en `.git-blame-ignore-revs`. Con esta orden, `git blame` se los salta:

```sh
git config blame.ignoreRevsFile .git-blame-ignore-revs
```

## Pruebas

Las de un módulo están en `tests/<módulo>/`, y se encuentran solas: no hay ninguna lista que editar. `cpp20_add_test()`, en [cmake/Tests.cmake](cmake/Tests.cmake), registra cada una, y `cpp20_find_tool()`, en [cmake/Tools.cmake](cmake/Tools.cmake), busca los programas de fuera que necesite. Así se pasan solo las de un módulo, por ejemplo `driver`:

```sh
ctest --preset dev --tests-regex '^driver\.'
```

Una prueba nueva tiene que fallar sin el cambio que comprueba. Para que eso siga siendo verdad, `tests/<módulo>/planted_errors.json` guarda errores que se ponen a propósito en el código, de uno en uno, y alguna prueba tiene que notarlos todos:

```sh
python3 tools/planted_errors.py abi
```

La cobertura no se exige, pero ayuda a ver qué no se ejecuta nunca. Con GCC:

```sh
cmake --workflow --preset coverage
uv run --project tools gcovr --filter include/ --filter src/ --txt - build/coverage
```

Todavía no hay pruebas que metan datos al azar. Las que se añadan llevarán la etiqueta `fuzz` y durarán 5 segundos, o los que diga la variable `FUZZ_SECONDS`.

## Cómo se escribe el código

El código compila sin avisos con MSVC, GCC y Clang.

- Un parámetro que no se usa se queda sin nombre. `[[maybe_unused]]` es para el que solo se usa en algunas configuraciones.
- Una conversión que puede perder datos lleva `static_cast`, y antes se comprueba que el valor cabe.
- Un `switch` sobre un `enum` trata todos los casos, o su `default` da un error interno. Nunca deja pasar en silencio lo que no conoce.
- La memoria y los archivos pertenecen siempre a un objeto que los libera, como `std::unique_ptr` o `std::ofstream`. No hay `new` ni `delete` sueltos.
- Si el enlazador no encuentra un símbolo, casi siempre falta un archivo en `SOURCES` o un módulo en `DEPENDS`, en el `CMakeLists.txt` de la carpeta.

Los avisos se corrigen; no se silencian. Si uno se equivoca, se calla solo en esa línea y con el motivo al lado: `// NOLINT(nombre-de-la-comprobación): motivo`.

## Qué comprueba el CI

| Trabajo | Qué hace |
|---|---|
| Linux, con GCC 15 y con Clang 21 | los presets `dev` y `asan`. Con GCC, además, los errores puestos a propósito |
| Windows, con MSVC | los presets `dev` y `release` |
| README | sigue sus órdenes, tal como están escritas, en una carpeta vacía |
| Format, analysis and types | `tools/lint.py`, los enlaces entre documentos y los `Dockerfile`, cuando los haya |
| Coverage | publica el informe de cobertura |
| Fuzzing | un minuto de cada prueba con la etiqueta `fuzz`, cuando las haya |
| Security | busca claves en todo el historial, fallos en los flujos de GitHub, avisos de seguridad y licencias de las dependencias, y pasa CodeQL. Se repite cada lunes, aunque nada cambie |

`main` solo admite un pull request con el trabajo `required` en verde, y ese falla si falla cualquiera de los otros. Si aun así `main` se rompe, arreglarlo va antes que lo demás; si no es cosa de minutos, se revierte el cambio y se arregla en su rama.

## Dependencias

La única biblioteca es GoogleTest, y solo la usan las pruebas. Para subirla se cambian su versión y su huella en [cmake/GoogleTestDependency.cmake](cmake/GoogleTestDependency.cmake).

Dependabot propone cada semana las versiones nuevas de las acciones de GitHub y de `tools/uv.lock`. Las imágenes de contenedor y la versión de uv, que están escritas en los flujos, se suben a mano. Las acciones se fijan por el SHA completo, con la versión en un comentario.

## Publicar una versión

1. Un pull request cambia la versión en `CMakeLists.txt` y, en `CHANGELOG.md`, el título «Unreleased» por la versión y la fecha: `## [0.2.0] - 2027-03-01`. Ese pull request ensaya la publicación: construye los paquetes de Linux y de Windows, los prueba y los deja para descargar, sin firmarlos ni publicarlos. Si la sección de la versión no dice nada, falla.
2. Con el cambio en `main`, se pone la etiqueta de esa versión, como `v0.2.0`, en el commit que ha dejado allí ese pull request, y se sube. No se publica nada si no coincide con la versión de `CMakeLists.txt` o si `main` nunca ha estado en ese commit.

El flujo se ensaya solo cada lunes, y en cualquier momento desde la pestaña Actions, con «Release» y «Run workflow».

Cada programa lleva dentro sus bibliotecas, para no depender de las del sistema. El de Linux se construye en Alpine, porque las del Ubuntu de GitHub necesitan un procesador con AVX2. Una de las de Alpine, musl, pide en su licencia que su aviso acompañe al programa. Está en `.github/licenses/`, copiado del archivo `COPYRIGHT` de su código, y si Alpine cambia de versión de musl, el flujo falla hasta que se añade el de la nueva.

## Fallos de seguridad

No van en un issue. [SECURITY.md](SECURITY.md) dice cómo avisar en privado.

// Forty-two programs that use much more than this compiler knows. Only the empty one and the
// one that only has a main can end well, and none can bring the compiler down.

#include <compiler/driver/Phases.h>
#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <cstddef>
#include <filesystem>
#include <format>
#include <iterator>
#include <sstream>
#include <string>
#include <string_view>

#include "run_driver.h"

using namespace cpp20::compiler;
using namespace cpp20::compiler::driver;
namespace fs = std::filesystem;

namespace {

const fs::path BATTERY = SOURCE_DIR "/tests/battery";

struct Program {
    std::string_view name;
    std::string_view place;  // of the first error, or nothing if there is none
    std::string_view message;
};

constexpr Program PROGRAMS[] = {
    {"valid/01_vacio.cpp", "", ""},
    {"valid/02_variable_global.cpp", "1:5", "característica no admitida: variables [E2002]"},
    {"valid/03_main_minimo.cpp", "", ""},
    {"valid/04_hola_printf.cpp", "1:1",
     "característica no admitida: directivas del preprocesador [E1002]"},
    {"valid/05_aritmetica.cpp", "2:5", "característica no admitida: variables [E2002]"},
    {"valid/06_control.cpp", "2:5", "característica no admitida: variables [E2002]"},
    {"valid/07_funciones.cpp", "1:9", "característica no admitida: parámetros de función [E2002]"},
    {"valid/08_punteros.cpp", "1:10", "característica no admitida: parámetros de función [E2002]"},
    {"valid/09_struct.cpp", "1:1", "característica no admitida: estructuras [E2002]"},
    {"valid/10_clase.cpp", "1:1", "característica no admitida: clases con métodos [E2002]"},
    {"valid/11_namespace_enum.cpp", "1:1",
     "característica no admitida: espacios de nombres [E2002]"},
    {"valid/12_herencia.cpp", "1:1", "característica no admitida: estructuras [E2002]"},
    {"valid/13_sobrecarga.cpp", "1:7", "característica no admitida: parámetros de función [E2002]"},
    {"valid/14_plantilla.cpp", "1:1", "característica no admitida: plantillas [E2002]"},
    {"valid/15_lambda.cpp", "2:5", "característica no admitida: variables [E2002]"},
    {"valid/16_excepciones.cpp", "1:1", "característica no admitida: estructuras [E2002]"},
    {"valid/17_constexpr.cpp", "1:1", "característica no admitida: funciones constexpr [E2002]"},
    {"valid/18_conceptos.cpp", "1:1", "característica no admitida: plantillas [E2002]"},
    {"valid/19_espacial.cpp", "1:1",
     "característica no admitida: directivas del preprocesador [E1002]"},
    {"valid/20_corrutina.cpp", "1:1",
     "característica no admitida: directivas del preprocesador [E1002]"},
    {"valid/21_modulo.cppm", "1:1", "característica no admitida: módulos [E2002]"},
    {"valid/22_literales.cpp", "1:1",
     "característica no admitida: directivas del preprocesador [E1002]"},
    {"valid/23_macros.cpp", "1:1",
     "característica no admitida: directivas del preprocesador [E1002]"},
    {"valid/24_biblioteca.cpp", "1:1",
     "característica no admitida: directivas del preprocesador [E1002]"},
    {"invalid/i01_falta_punto_y_coma.cpp", "1:22", "se esperaba «;» [E2001]"},
    {"invalid/i02_identificador_desconocido.cpp", "1:21",
     "característica no admitida: expresiones que no son un literal [E2002]"},
    {"invalid/i03_redefinicion.cpp", "1:5", "característica no admitida: variables [E2002]"},
    {"invalid/i04_tipo_incompatible.cpp", "1:14", "característica no admitida: variables [E2002]"},
    {"invalid/i05_asignar_const.cpp", "1:14",
     "característica no admitida: tipos distintos de int [E2002]"},
    {"invalid/i06_miembro_privado.cpp", "1:1",
     "característica no admitida: clases con métodos [E2002]"},
    {"invalid/i07_numero_argumentos.cpp", "1:7",
     "característica no admitida: parámetros de función [E2002]"},
    {"invalid/i08_cadena_sin_cerrar.cpp", "1:1",
     "característica no admitida: tipos distintos de int [E2002]"},
    {"invalid/i09_comentario_sin_cerrar.cpp", "2:1", "comentario sin cerrar [E1003]"},
    {"invalid/i10_parentesis.cpp", "1:11", "se esperaba «)» [E2001]"},
    {"invalid/i11_include_inexistente.cpp", "1:1",
     "característica no admitida: directivas del preprocesador [E1002]"},
    {"invalid/i12_error_directiva.cpp", "1:1",
     "característica no admitida: directivas del preprocesador [E1002]"},
    {"invalid/i13_texto_libre.cpp", "1:1", "se esperaba una declaración [E2001]"},
    {"invalid/i14_break_fuera.cpp", "1:14",
     "característica no admitida: sentencias distintas de return [E2002]"},
    {"invalid/i15_concepto_no_cumple.cpp", "1:1", "característica no admitida: plantillas [E2002]"},
    {"invalid/i16_return_en_void.cpp", "1:1",
     "característica no admitida: tipos distintos de int [E2002]"},
    {"invalid/i17_if_sin_endif.cpp", "1:1",
     "característica no admitida: directivas del preprocesador [E1002]"},
    {"invalid/i18_binario.cpp", "1:1",
     "carácter no admitido fuera de una cadena o un comentario: «<FB>» [E1001]"},
};

struct Checked {
    bool isRight;
    std::string errors;
};

Checked check(const std::string& text) {
    std::ostringstream output;
    std::ostringstream errors;
    Session session({}, output, errors);
    const auto tokens = openUnit(session, session.sources.add("a.cpp", text));
    const bool isRight = analyze(*tokens, session) != nullptr;
    return {isRight, errors.str()};
}

}  // namespace

TEST(BatteryTest, SaysWhyItRejectsEachProgram) {
    for (const auto& [name, place, message] : PROGRAMS) {
        const Checked checked = check(read(BATTERY / name));
        EXPECT_EQ(checked.isRight, place.empty()) << name;
        if (place.empty()) {
            EXPECT_EQ(checked.errors, "") << name;
        } else {
            EXPECT_THAT(checked.errors,
                        testing::StartsWith(std::format("a.cpp:{}: error: {}\n", place, message)))
                << name;
        }
    }
}

// Cut at each byte, so that anything can be the last thing in the file. The answer is always
// the same: either there is a tree or there is an error.
TEST(BatteryTest, EndsWithEveryPrefixOfEveryProgram) {
    std::size_t programs = 0;
    for (const auto& entry : fs::recursive_directory_iterator(BATTERY)) {
        if (!entry.is_regular_file()) {
            continue;
        }
        ++programs;
        const std::string text = read(entry.path());
        for (std::size_t length = 0; length < text.size(); ++length) {
            const Checked checked = check(text.substr(0, length));
            ASSERT_EQ(checked.isRight, checked.errors.empty()) << entry.path() << ": " << length;
        }
    }
    EXPECT_EQ(programs, std::size(PROGRAMS));
}

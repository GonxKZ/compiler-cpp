// The whole message for programs that are wrong, as whoever writes them sees it.

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <string>
#include <string_view>
#include <vector>

#include "run_driver.h"

using namespace cpp20::compiler::driver;

TEST(ErrorsTest, ShowsWhereEachMistakeIs) {
    struct Case {
        std::string_view program;
        std::string_view errors;
    };
    const std::vector<Case> cases{
        {"int main() { return @1; }\n",
         "a.cpp:1:21: error: carácter no admitido fuera de una cadena o un comentario: «@» "
         "[E1001]\n"
         "int main() { return @1; }\n"
         "                    ^\n"},
        {"#include <cstdio>\nint main() { return 0; }\n",
         "a.cpp:1:1: error: característica no admitida: directivas del preprocesador [E1002]\n"
         "#include <cstdio>\n"
         "^\n"},
        {"int main() { return 0; }\n/* hasta aquí\n",
         "a.cpp:2:1: error: comentario sin cerrar [E1003]\n"
         "/* hasta aquí\n"
         "^\n"},
        {"int main() {\n    return 'a;\n}\n",
         "a.cpp:2:12: error: carácter sin cerrar [E1004]\n"
         "    return 'a;\n"
         "           ^\n"},
        {"int main() { return 0b12; }\n",
         "a.cpp:1:24: error: la cifra «2» no existe en base 2 [E1006]\n"
         "int main() { return 0b12; }\n"
         "                       ^\n"},
        {"int main() { return 99999999999999999999; }\n",
         "a.cpp:1:21: error: el número no cabe en ningún tipo entero [E1008]\n"
         "int main() { return 99999999999999999999; }\n"
         "                    ^\n"},
        // The mark goes below its character also after a tab and after two bytes for one letter.
        {"int main() {\n\treturn /* ñ */ '\\q';\n}\n",
         "a.cpp:2:19: error: escape desconocido: «\\q» [E1010]\n"
         "\treturn /* ñ */ '\\q';\n"
         "\t                ^\n"},
        {"int main() {\n    return 42\n}\n",
         "a.cpp:2:14: error: se esperaba «;» [E2001]\n"
         "    return 42\n"
         "             ^\n"},
        {"int main() {\r\n    return (42;\r\n}\r\n",
         "a.cpp:2:15: error: se esperaba «)» [E2001]\n"
         "    return (42;\n"
         "              ^\n"},
        {"template <typename T>\nT same(T value) { return value; }\nint main() { return 0; }\n",
         "a.cpp:1:1: error: característica no admitida: plantillas [E2002]\n"
         "template <typename T>\n"
         "^\n"},
        {"int main() { return 0; }\n}\n",
         "a.cpp:2:1: error: sobra «}» [E2003]\n"
         "}\n"
         "^\n"},
        {"int f() { }\nint main() { return 0; }\n",
         "a.cpp:1:5: error: característica no admitida: funciones sin return [E3002]\n"
         "int f() { }\n"
         "    ^\n"},
        {"int f() { return 1; }\nint f() { return 2; }\n",
         "a.cpp:2:5: error: «f» ya está definida [E3003]\n"
         "int f() { return 2; }\n"
         "    ^\n"
         "a.cpp:1:5: nota: la primera definición es esta\n"
         "int f() { return 1; }\n"
         "    ^\n"},
        {"int main() { return \"no\"; }\n",
         "a.cpp:1:21: error: no se puede convertir «const char[3]» en «int» [E3004]\n"
         "int main() { return \"no\"; }\n"
         "                    ^\n"},
        {"int main() { return; }\n",
         "a.cpp:1:14: error: «main» tiene que devolver un «int» [E3005]\n"
         "int main() { return; }\n"
         "             ^\n"},
        // Two mistakes, in the order of the file.
        {"int f() { return ; ); }\nint main() { return 1 2; }\n",
         "a.cpp:1:20: error: se esperaba una sentencia [E2001]\n"
         "int f() { return ; ); }\n"
         "                   ^\n"
         "a.cpp:2:22: error: se esperaba «;» [E2001]\n"
         "int main() { return 1 2; }\n"
         "                     ^\n"},
    };
    for (const auto& [program, errors] : cases) {
        write("a.cpp", std::string(program));
        const Outcome result = runDriver({"-c", "a.cpp"});
        EXPECT_EQ(result.exitCode, 1) << program;
        EXPECT_EQ(result.err, errors);
        EXPECT_EQ(result.out, "") << program;
    }
    EXPECT_THAT(filesHere(), testing::ElementsAre("a.cpp"));
}

TEST(ErrorsTest, CountsTheOnesThatItDoesNotShow) {
    std::string program;
    for (int i = 0; i < 25; ++i) {
        program += "@\n";
    }
    write("a.cpp", program);
    const Outcome result = runDriver({"-fsyntax-only", "a.cpp"});
    EXPECT_EQ(result.exitCode, 1);
    EXPECT_THAT(result.err, testing::HasSubstr("a.cpp:20:1: error: "));
    EXPECT_THAT(result.err,
                testing::EndsWith("cpp20-compiler: errores que no se enseñan: 5 (el límite es "
                                  "20)\n"));
    EXPECT_THAT(result.err, testing::Not(testing::HasSubstr("a.cpp:21:1:")));
}

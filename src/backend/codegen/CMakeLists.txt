cpp20_add_module(codegen
    SOURCES CodeGenerator.cpp
    HEADERS CodeGenerator.h
    DEPENDS ir machine utils
)
